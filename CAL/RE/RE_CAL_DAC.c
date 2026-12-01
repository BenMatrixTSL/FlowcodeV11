// CRC: 3DA5483D3EF86CFE38B5E3C960DE4A450F4A8F52EB843F07885658CF772A75159A66A2BA1661F17A474E873DCF461361E1AAA3F9717AFC52EAF54DB39CA65553D40765EF942CB299A9B11F738DF98E151EE9A22C41ED687149F9378D4E653320944AC93456EAE0EF40CF366A5400B598BEFEFA583226B530945550921A2EF2A455DD1B988CE076C23B139A8A2EE4D1F6681A1A85EA1B3E9FBEFBBACEE38A0F4035B30C3F25B66545549D34A0D5AD11F34B9469139573A0E635EE658923DF5B9D9DB5368B7BD4C415A3E761B0B04467EFC0CE2C344F21BA45
// REVISION: 3.0
// GUID: FF87F4D4-1FBA-40C0-9645-03CE74DB5178
// DATE: 01\12\2026
// DIR: CAL\RE\RE_CAL_DAC.c
/*********************************************************************
 *                  Flowcode CAL DAC File
 *
 * File: RE_CAL_DAC.c
 *
 * (c) 2016 Matrix Multimedia Ltd.
 * http://www.matrixmultimedia.com
 *
 * Software License Agreement
 *
 * The software supplied herewith by Matrix Multimedia Ltd (the
 * “Company”) for its Flowcode graphical programming language is
 * intended and supplied to you, the Company’s customer, for use
 * solely and exclusively on the Company's products. The software
 * is owned by the Company, and is protected under applicable
 * copyright laws. All rights are reserved. Any use in violation
 * of the foregoing restrictions may subject the user to criminal
 * sanctions under applicable laws, as well as to civil liability
 * for the breach of the terms and conditions of this licence.
 *
 * THIS SOFTWARE IS PROVIDED IN AN “AS IS” CONDITION. NO WARRANTIES,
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
 * 310516 | BR | Created
 * 301126 |    | Rewritten for Renesas RA on the FSP device header
 */


/*********************************************************************
 * Renesas RA4M1 DAC12 (one 12-bit channel, DA0 on P014 = Arduino A0)
 *
 * Register sequence follows the Renesas FSP driver ra/fsp/src/r_dac/r_dac.c
 * (R_DAC_Open, R_DAC_Write, R_DAC_Start, R_DAC_Stop, R_DAC_Close).
 * RA4M1 BSP features: DAVREFCR present, no output amplifier (DAAMPCR),
 * no charge pump (DAPC).
 *
 * MX_DAC_CHANNEL_X : 1 = DA0 (P014) - the only DAC12 channel on RA4M1
 * MX_DAC_VREF_X    : 0 = AVCC0/AVSS0 (default), 1 = VREFH/VREFL,
 *                    2 = internal reference/AVSS0
 * Output           : 0..4095, right aligned
 ********************************************************************/


#define MX_DAC_CHANNEL_X		CAL_APPEND(MX_DAC_CHANNEL_, MX_DAC_NUM)
#define MX_DAC_VREF_X			CAL_APPEND(MX_DAC_VREF_, MX_DAC_NUM)


CALFUNCTION(void, FC_CAL_DAC_Enable_, (void));
CALFUNCTION(void, FC_CAL_DAC_SetOutput_, (MX_UINT16 Output));
CALFUNCTION(void, FC_CAL_DAC_Disable_, (void));


#ifndef MX_RE_DAC_SHARED
#define MX_RE_DAC_SHARED

	#define MX_RE_DAC_MSTPD_BIT		(20U)		// MSTPCRD.MSTPD20 = DAC12 (FSP bsp_module_stop.h: 1U << (20U - unit))
	#define MX_RE_DAC_DA0_PORT		(0U)		// DA0 = P014
	#define MX_RE_DAC_DA0_PIN		(14U)

	// DAVREFCR.REF codes (FSP r_dac.h dac_ref_volt_sel_t)
	#define MX_RE_DAC_REF_AVCC0		(0x01U)		// DAC_VREF_AVCC0_AVSS0
	#define MX_RE_DAC_REF_IVREF		(0x03U)		// DAC_VREF_IVREF_AVSS0
	#define MX_RE_DAC_REF_VREFH		(0x06U)		// DAC_VREF_VREFH_VREFL

	static void MX_RE_DAC_Enable(MX_UINT8 Vref)
	{
		// Module clock on (R_BSP_MODULE_START(FSP_IP_DAC, 0))
		RA_MSTP_START(MSTPCRD, MX_RE_DAC_MSTPD_BIT);

		// Pin to analog mode (ASEL=1, PMR=0, PDR=0)
		RA_PinAnalog(MX_RE_DAC_DA0_PORT, MX_RE_DAC_DA0_PIN);

		// R_DAC_Open
		R_DAC->DACR &= (uint8_t)~R_DAC_DACR_DAOE_Msk;		// DAOE0 = 0 (output off while configuring)
		R_DAC->DADPR = 0U;									// DPSEL = 0: right aligned data
		R_DAC->DAADSCR = 0U;								// no D/A - A/D synchronisation

		R_DAC->DAVREFCR = 0U;
		if (Vref == 2)
		{
			// Internal reference: DADR = 0, wait 10us, select it, enable output, wait 5us
			R_DAC->DADR[0] = 0U;
			delay_us(10);
			R_DAC->DAVREFCR = MX_RE_DAC_REF_IVREF;
			R_DAC->DACR |= (uint8_t)R_DAC_DACR_DAOE_Msk;
			delay_us(5);
		}
		else if (Vref == 1)
			R_DAC->DAVREFCR = MX_RE_DAC_REF_VREFH;
		else
			R_DAC->DAVREFCR = MX_RE_DAC_REF_AVCC0;
		(void)R_DAC->DAVREFCR;								// FSP_REGISTER_READ
	}

	static void MX_RE_DAC_SetOutput(MX_UINT16 Output)
	{
		// R_DAC_Write then R_DAC_Start (as STARM: HAL_DAC_SetValue + HAL_DAC_Start)
		R_DAC->DADR[0] = (uint16_t)(Output & 0x0FFFU);
		if (!(R_DAC->DACR & R_DAC_DACR_DAOE_Msk))
			R_DAC->DACR |= (uint8_t)R_DAC_DACR_DAOE_Msk;		// DAOE0 = 1
	}

	static void MX_RE_DAC_Disable(void)
	{
		// R_DAC_Stop + R_DAC_Close
		R_DAC->DACR &= (uint8_t)~R_DAC_DACR_DAOE_Msk;		// DAOE0 = 0
		RA_MSTP_STOP(MSTPCRD, MX_RE_DAC_MSTPD_BIT);

		// Pin back to a digital input (STARM: GPIO_MODE_INPUT)
		RA_PinGPIO(MX_RE_DAC_DA0_PORT, MX_RE_DAC_DA0_PIN);
		RA_PFS_UNLOCK();
		RA_PFS(MX_RE_DAC_DA0_PORT, MX_RE_DAC_DA0_PIN) &= ~RA_PFS_PDR;
		RA_PFS_LOCK();
	}

#endif // MX_RE_DAC_SHARED


// Vref selection from the component property (undefined or empty = 0 = AVCC0)
#if (MX_DAC_VREF_X + 0) == 1
	#define MX_RE_DAC_VREF_SEL		1
#elif (MX_DAC_VREF_X + 0) == 2
	#define MX_RE_DAC_VREF_SEL		2
#else
	#define MX_RE_DAC_VREF_SEL		0
#endif


#if (MX_DAC_CHANNEL_X == 1)

	CALFUNCTION(void, FC_CAL_DAC_Enable_, (void))
	{
		MX_RE_DAC_Enable(MX_RE_DAC_VREF_SEL);
	}


	CALFUNCTION(void, FC_CAL_DAC_SetOutput_, (MX_UINT16 Output))
	{
		MX_RE_DAC_SetOutput(Output);
	}


	CALFUNCTION(void, FC_CAL_DAC_Disable_, (void))
	{
		MX_RE_DAC_Disable();
	}

#else

	#error "RA4M1 has one DAC12 channel: MX_DAC_CHANNEL must be 1 (DA0 on P014)"

#endif

#undef MX_RE_DAC_VREF_SEL


