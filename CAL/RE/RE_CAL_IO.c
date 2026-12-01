// CRC: 3DA5483D3EF86CFE38B5E3C960DE4A459744F5942CE158A6A1265CF6DA70E274DD04A5F8AD9BEEB1823278EF8F2BA19CE1AAA3F9717AFC52EAF54DB39CA65553D40765EF942CB299A9B11F738DF98E15C42C08FB1AE9630D2C01C976C3F729CC560EBB422459DD01DD0615022BBF3F9779F9601787125617312D1F20059EF0211AB3BD74C9CB30B5FDC832070905DE67E7F6A10C982CABA13078B8B62D5863B781550AF89ACAA868549D34A0D5AD11F3C522D8BCF2318512997A2801D153F285CB6D448E3C1544B0FFCF1C90B393605E9F32B96E9FC2F3A9
// REVISION: 3.0
// GUID: B4DCF4E3-47B7-4710-9EF4-A6BB7FC83516
// DATE: 01\12\2026
// DIR: CAL\RE\RE_CAL_IO.c
/*********************************************************************
 *                  Flowcode CAL IO File
 *
 * File: RE_CAL_IO.c
 *
 * (c) 2026 Matrix TSL
 * http://www.matrixtsl.com
 *
 * Software License Agreement
 *
 * The software supplied herewith by Matrix TSL (the
 * solely and exclusively on the Company's products. The software
 * is owned by the Company, and is protected under applicable
 * copyright laws. All rights are reserved. Any use in violation
 * of the foregoing restrictions may subject the user to criminal
 * sanctions under applicable laws, as well as to civil liability
 * for the breach of the terms and conditions of this licence.
 *
 * WHETHER EXPRESS, IMPLIED OR STATUTORY, INCLUDING, BUT NOT LIMITED
 * TO, IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A
 * PARTICULAR PURPOSE APPLY TO THIS SOFTWARE. THE COMPANY SHALL NOT,
 * IN ANY CIRCUMSTANCES, BE LIABLE FOR SPECIAL, INCIDENTAL OR
 * CONSEQUENTIAL DAMAGES, FOR ANY REASON WHATSOEVER.
 *
 * Changelog:
 *
 *  date  | by | description
 * -------+----+-----------------------------------------------------
 * 301126 |    | Rewritten to the STARM CAL interface on the Renesas FSP
 *        |    | device header (R7FA*.h via ra_device.h)
 */

/*
 * RA port registers, always accessed as 32-bit words (the 16-bit aliases in
 * the vendor header are mirrored relative to the 32-bit bit positions):
 *
 *   PCNTR1  bits 15:0 PDR  (1 = output)      bits 31:16 PODR (output data)
 *   PCNTR2  bits 15:0 PIDR (input data)      bits 31:16 EIDR
 *   PCNTR3  bits 15:0 POSR (write 1 = set)   bits 31:16 PORR (write 1 = clear)
 *
 * Like the STARM CAL, the _DDR variants also return a pin to plain GPIO if a
 * peripheral (PmnPFS.PMR) or analog input (PmnPFS.ASEL) had claimed it. Pull-up
 * and open-drain settings in PmnPFS are left as they are.
 */

#include "RE_CAL_IO.h"


// Clear PMR/ASEL on any masked pin that a peripheral or the ADC has claimed
static void FC_CAL_Port_ToGPIO__x (RA_PORT_TypeDef *PORT, MX_UINT16 Mask)
{
	MX_UINT32 port = RA_PORT_INDEX(PORT);
	MX_UINT32 m = Mask;
	MX_UINT32 pin;

	while (m)
	{
		pin = (MX_UINT32)__builtin_ctz(m);
		m &= m - 1U;
		if (RA_PFS(port, pin) & (RA_PFS_PMR | RA_PFS_ASEL))
			RA_PinGPIO(port, pin);
	}
}


static void FC_CAL_Port_Out__x (RA_PORT_TypeDef *PORT, MX_UINT16 OutMask, MX_UINT16 OutValue)
{
	MX_UINT32 set = (MX_UINT32)(OutValue & OutMask);
	MX_UINT32 clr = (MX_UINT32)(~OutValue & OutMask);

	PORT->PCNTR3 = set | (clr << 16);
}


static void FC_CAL_Port_Out_DDR__x (RA_PORT_TypeDef *PORT, MX_UINT16 OutMask, MX_UINT16 OutValue)
{
	// Output level first, then direction, so the pin does not glitch
	FC_CAL_Port_Out__x(PORT, OutMask, OutValue);
	PORT->PCNTR1 |= (MX_UINT32)OutMask;
	FC_CAL_Port_ToGPIO__x(PORT, OutMask);
}


static MX_UINT16 FC_CAL_Port_In__x (RA_PORT_TypeDef *PORT, MX_UINT16 InMask, MX_UINT16 Shift)
{
	return (MX_UINT16)(((PORT->PCNTR2 & 0xFFFFUL) & InMask) >> Shift);
}


// Switch the selected pins to digital inputs without touching pull-up configuration
static void FC_CAL_Port_SetInput__x (RA_PORT_TypeDef *PORT, MX_UINT16 InMask)
{
	PORT->PCNTR1 &= ~(MX_UINT32)InMask;
	FC_CAL_Port_ToGPIO__x(PORT, InMask);
}


static MX_UINT16 FC_CAL_Port_In_DDR__x (RA_PORT_TypeDef *PORT, MX_UINT16 InMask, MX_UINT16 Shift)
{
	FC_CAL_Port_SetInput__x(PORT, InMask);

	return (MX_UINT16)(((PORT->PCNTR2 & 0xFFFFUL) & InMask) >> Shift);
}


static MX_UINT16 FC_CAL_Bit_In__x (RA_PORT_TypeDef *PORT, MX_UINT16 Pin)
{
	return (MX_UINT16)((PORT->PCNTR2 >> Pin) & 1UL);
}


static MX_UINT16 FC_CAL_Bit_In_DDR__x (RA_PORT_TypeDef *PORT, MX_UINT16 Pin)
{
	FC_CAL_Port_SetInput__x(PORT, (MX_UINT16)(1U << Pin));

	return (MX_UINT16)((PORT->PCNTR2 >> Pin) & 1UL);
}


// Enable or disable the internal pull-up on a pin (RA has pull-ups only)
static void FC_CAL_Port_SetPullUp__x (RA_PORT_TypeDef *PORT, MX_UINT16 Pin, MX_UINT8 Enable)
{
	MX_UINT32 port = RA_PORT_INDEX(PORT);

	RA_PFS_UNLOCK();
	if (Enable)
		RA_PFS(port, Pin) |= RA_PFS_PCR;
	else
		RA_PFS(port, Pin) &= ~RA_PFS_PCR;
	RA_PFS_LOCK();
}

