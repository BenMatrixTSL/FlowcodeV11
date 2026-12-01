// CRC: 3DA5483D3EF86CFE38B5E3C960DE4A451F636C310EB697443F03ED852C0FD0759A66A2BA1661F17A474E873DCF461361E1AAA3F9717AFC52EAF54DB39CA65553D40765EF942CB299A9B11F738DF98E15769FCFAF02CBF685CDBFA8D1F911BDD94350043AAAB068B7CAF5F615B099745591076A00979ED23A22A7BF9911BD89986A065EC097F17E73B290B121AE5623BE0C9465388C9D133B0C1E90EB2B35305C3254AFE71B18B452549D34A0D5AD11F3E725CD8AD0CDE1350BFB9B0B08A8ACC1CFC649AF996F081561112B2378F6127E5D3A7ED706D09BBA
// REVISION: 3.0
// GUID: 289259A4-6EA0-4DA8-8426-94DA4D30BBD4
// DATE: 01\12\2026
// DIR: CAL\RE\RE_CAL_ADC.c
/*********************************************************************
 *                  Flowcode CAL ADC File
 *
 * File: RE_CAL_ADC.c
 *
 * (c) 2016 Matrix TSL.
 * http://www.matrixtsl.com
 *
 * Software License Agreement
 *
 * The software supplied herewith by Matrix TSL (the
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
 * 060911 | BR | Created
 * 210911 | BR | Updated to include all ADC type files
 * 020312 | BR | Updated to v5.1 CAL Schema
 * 230512 | BR | Added XMEGA functionality
 * 171212 | BR | Moved the code to begin the sample to allow for more optimised ADC readings
 * 030713 | LM | Standard API calls
 * 240414 | LM | Additions to support Touch via ADC
 * 170914 | LM | Additions to support Touch via ADC (some types now actually work!)
 * 011216 | LM | ST ARM updates and fixes
 * 301126 |    | Rewritten for Renesas RA on the FSP device header
 */


/*********************************************************************
 * Renesas RA4M1 ADC140 (14-bit successive approximation, unit 0)
 *
 * Polled single-scan conversion of one channel, software triggered.
 * Register sequence follows the Renesas FSP driver ra/fsp/src/r_adc/r_adc.c
 * (r_adc_open_sub, r_adc_scan_cfg, R_ADC_ScanStart, R_ADC_Read, R_ADC_Close).
 *
 * API (identical to STARM_CAL_ADC.c):
 *   FC_CAL_ADC_Enable_X(Channel, Conv_Speed, Vref, T_Charge)
 *   FC_CAL_ADC_Sample_X(Sample_Mode)   0 = 8-bit result, else full resolution
 *   FC_CAL_ADC_Disable_X()
 *
 * Channel    : ANxxx number (the chip definition's adc='n' pin attribute).
 *              Channels outside the RA4M1 channel mask make Sample return 0.
 * Conv_Speed : sampling state count (ADSSTRn, states of ADCLK = PCLKC) as given
 *              by the chip definition <adc><speed> options (0x13 / 0x1F / 0x3F).
 *              0 selects the reset default (0x0D). Clamped to 7..255.
 * Vref       : 0 = AVCC0 (default), 1 = VREFH0 pin, 2 = internal reference.
 *              (ADHVREFCNT.HVSEL; RA4M1 has BSP_FEATURE_ADC_HAS_ADHVREFCNT = 1)
 * T_Charge   : acquisition time in microseconds. Converted to sampling states
 *              (T_Charge * PCLKC MHz); the longer of this and Conv_Speed is used,
 *              capped at 255 states (5.3 us at PCLKC = 48 MHz).
 *
 * Full resolution: 12-bit (MX_ADC_BITS_12, chip definition bits='12') or
 * 14-bit when MX_ADC_BITS_14 is defined.
 ********************************************************************/


//ADC Function Prototypes
CALFUNCTION(void, FC_CAL_ADC_Enable_, (MX_UINT8 Channel, MX_UINT8 Conv_Speed, MX_UINT8 Vref, MX_UINT8 T_Charge));
CALFUNCTION(MX_UINT16, FC_CAL_ADC_Sample_, (MX_UINT8 Sample_Mode));
CALFUNCTION(void, FC_CAL_ADC_Disable_, (void));


// Shared state and helpers - the RA4M1 has a single ADC unit, so every
// instance (MX_ADC_REF1/2/3) drives the same hardware and shares this state.
#ifndef MX_RE_ADC_SHARED
#define MX_RE_ADC_SHARED

	#define MX_RE_ADC_MSTPD_BIT			(16U)		// MSTPCRD.MSTPD16 = ADC140 (FSP bsp_module_stop.h: 1U << (16U - unit))
	#define MX_RE_ADC_SST_MIN			(7U)		// FSP r_adc.h ADC_SAMPLE_STATE_COUNT_MIN
	#define MX_RE_ADC_SST_MAX			(255U)		// FSP r_adc.h ADC_SAMPLE_STATE_COUNT_MAX
	#define MX_RE_ADC_SST_DEFAULT		(0x0DU)		// ADSSTRn reset value
	#define MX_RE_ADC_NO_PIN			(0xFFU)
	#define MX_RE_ADC_NO_CHANNEL		(0xFFU)
	#define MX_RE_ADC_VALID_MASK		(0x03FF7FFFUL)	// FSP bsp_feature.h BSP_FEATURE_ADC_UNIT_0_CHANNELS_MASK (RA4M1): AN000-014, AN016-025

	#ifdef MX_ADC_BITS_14
		#define MX_RE_ADC_ADPRC			(3U)		// ADC_RESOLUTION_14_BIT
		#define MX_RE_ADC_SHIFT_8BIT	(6U)
	#else
		#define MX_RE_ADC_ADPRC			(0U)		// ADC_RESOLUTION_12_BIT
		#define MX_RE_ADC_SHIFT_8BIT	(4U)
	#endif

	// ANxxx -> pin, encoded (port << 4) | pin. RA4M1 (R7FA4M1AB3CFM, LQFP64).
	// Source: Arduino ArduinoCore-renesas variants/MINIMA and UNOWIFIR4 pinmux.inc
	// (PIN_ANALOG|CHANNEL_n entries), identical for both boards.
	// AN011-AN014 and AN023-AN025 only exist on the 100-pin package and are left
	// unmapped (conversion still works, the pin is simply not switched to analog).
	static const MX_UINT8 MX_RE_ADC_PIN_TABLE[26] =
	{
		0x00, 0x01, 0x02, 0x03, 0x04,			// AN000-AN004 = P000-P004
		0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,		// AN005-AN010 = P010-P015
		0xFF, 0xFF, 0xFF, 0xFF, 0xFF,			// AN011-AN015 (not on LQFP64 / not present)
		0x50, 0x51, 0x52,						// AN016-AN018 = P500-P502
		0x13, 0x12, 0x11, 0x10,					// AN019-AN022 = P103, P102, P101, P100
		0xFF, 0xFF, 0xFF						// AN023-AN025 (100-pin package only)
	};

	static MX_UINT8  MX_RE_ADC_Channel = MX_RE_ADC_NO_CHANNEL;					// Channel selected by the last Enable
	static MX_UINT8  MX_RE_ADC_PinCode = MX_RE_ADC_NO_PIN;	// Pin currently held in analog mode
	static uint32_t  MX_RE_ADC_SavedPFS = 0;				// Its PmnPFS value before Enable

	// Return the analog pin to the configuration it had before Enable
	static void MX_RE_ADC_RestorePin(void)
	{
		if (MX_RE_ADC_PinCode != MX_RE_ADC_NO_PIN)
		{
			RA_PFS_UNLOCK();
			RA_PFS(MX_RE_ADC_PinCode >> 4, MX_RE_ADC_PinCode & 0x0F) = MX_RE_ADC_SavedPFS;
			RA_PFS_LOCK();
			MX_RE_ADC_PinCode = MX_RE_ADC_NO_PIN;
		}
	}

	static void MX_RE_ADC_Enable(MX_UINT8 Channel, MX_UINT8 Conv_Speed, MX_UINT8 Vref, MX_UINT8 T_Charge)
	{
		uint32_t states;
		uint32_t adcsr = 0;
		MX_UINT8 code = MX_RE_ADC_NO_PIN;

		if ((Channel > 31) || !((1UL << Channel) & MX_RE_ADC_VALID_MASK))
		{
			MX_RE_ADC_Channel = MX_RE_ADC_NO_CHANNEL;			// invalid: Sample returns 0
			return;
		}
		MX_RE_ADC_Channel = Channel;

		// ##-1- Pin to analog mode (save the previous PFS so Disable can restore it)
		code = MX_RE_ADC_PIN_TABLE[Channel];
		if (code != MX_RE_ADC_PinCode)
		{
			MX_RE_ADC_RestorePin();
			if (code != MX_RE_ADC_NO_PIN)
			{
				MX_RE_ADC_SavedPFS = RA_PFS(code >> 4, code & 0x0F);
				RA_PinAnalog(code >> 4, code & 0x0F);
				MX_RE_ADC_PinCode = code;
			}
		}

		// ##-2- Module clock on (R_BSP_MODULE_START(FSP_IP_ADC, 0))
		RA_MSTP_START(MSTPCRD, MX_RE_ADC_MSTPD_BIT);

		// ##-3- Stop any scan, then configure (r_adc_open_sub order:
		//       ADCSR, ADSTRGR, ADCER, ADADC, ADHVREFCNT)
		R_ADC0->ADCSR = 0U;										// single scan (ADCS=0), software trigger, no interrupts
		while (R_ADC0->ADCSR & R_ADC0_ADCSR_ADST_Msk);

		if (Vref == 2)
			adcsr |= R_ADC0_ADCSR_ADHSC_Msk;					// internal Vref requires low-power conversion mode
		R_ADC0->ADCSR   = (uint16_t)adcsr;
		R_ADC0->ADSTRGR = 0U;									// no hardware trigger
		R_ADC0->ADCER   = (uint16_t)(MX_RE_ADC_ADPRC << R_ADC0_ADCER_ADPRC_Pos);	// right aligned, no auto-clear, no diagnosis
		R_ADC0->ADADC   = 0U;									// no addition / averaging

		if (Vref == 2)
		{
			// Internal reference: discharge VREF node (HVSEL=3) for 1us, select it, wait 5us (FSP r_adc_open_sub / r_adc.h)
			R_ADC0->ADHVREFCNT = (uint8_t)(0x02U | R_ADC0_ADHVREFCNT_HVSEL_Msk);
			delay_us(1);
			R_ADC0->ADHVREFCNT = 0x02U;							// ADC_VREF_CONTROL_IVREF_AVSS0
			delay_us(5);
		}
		else if (Vref == 1)
			R_ADC0->ADHVREFCNT = 0x01U;							// ADC_VREF_CONTROL_VREFH0_AVSS0
		else
			R_ADC0->ADHVREFCNT = 0x00U;							// ADC_VREF_CONTROL_AVCC0_AVSS0

		// ##-4- Channel selection (r_adc_scan_cfg): group A = this channel only
		R_ADC0->ADANSA[0] = (Channel < 16) ? (uint16_t)(1UL << Channel) : 0U;
		R_ADC0->ADANSA[1] = (Channel < 16) ? 0U : (uint16_t)(1UL << (Channel - 16));
		R_ADC0->ADANSB[0] = 0U;
		R_ADC0->ADANSB[1] = 0U;
		R_ADC0->ADADS[0]  = 0U;
		R_ADC0->ADADS[1]  = 0U;
		R_ADC0->ADEXICR   = 0U;									// temperature sensor / internal Vref channels off
		R_ADC0->ADCMPCR   = 0U;									// window compare off
		R_ADC0->ADGSPCR   = 0U;

		// ##-5- Sampling time (R_ADC_SampleStateCountSet). States of ADCLK (PCLKC).
		states = (uint32_t)T_Charge * (RA_PCLKC_HZ / 1000000UL);
		if (Conv_Speed == 0)
			Conv_Speed = MX_RE_ADC_SST_DEFAULT;
		if (states < Conv_Speed)
			states = Conv_Speed;
		if (states < MX_RE_ADC_SST_MIN)
			states = MX_RE_ADC_SST_MIN;
		if (states > MX_RE_ADC_SST_MAX)
			states = MX_RE_ADC_SST_MAX;

		if (Channel < 16)
			R_ADC0->ADSSTR[Channel] = (uint8_t)states;
		else
			R_ADC0->ADSSTRL = (uint8_t)states;					// shared by AN016-AN025
	}

	static MX_UINT16 MX_RE_ADC_Sample(MX_UINT8 Sample_Mode)
	{
		MX_UINT16 iRetVal;

		if (MX_RE_ADC_Channel == MX_RE_ADC_NO_CHANNEL)
			return (0);

		// R_ADC_ScanStart: software trigger
		R_ADC0->ADCSR |= R_ADC0_ADCSR_ADST_Msk;

		// ADST clears itself at the end of a single scan (R_ADC_StatusGet)
		while (R_ADC0->ADCSR & R_ADC0_ADCSR_ADST_Msk);

		iRetVal = R_ADC0->ADDR[MX_RE_ADC_Channel];				// right aligned 12 or 14-bit

		if (!Sample_Mode)
			iRetVal >>= MX_RE_ADC_SHIFT_8BIT;					// 8-bit result

		return (iRetVal);
	}

	static void MX_RE_ADC_Disable(void)
	{
		// R_ADC_Close: stop scanning (module clock is left running so the next Enable is quick)
		R_ADC0->ADCSR = 0U;
		R_ADC0->ADANSA[0] = 0U;
		R_ADC0->ADANSA[1] = 0U;

		MX_RE_ADC_RestorePin();
	}

#endif // MX_RE_ADC_SHARED


CALFUNCTION(void, FC_CAL_ADC_Enable_, (MX_UINT8 Channel, MX_UINT8 Conv_Speed, MX_UINT8 Vref, MX_UINT8 T_Charge))
{
	MX_RE_ADC_Enable(Channel, Conv_Speed, Vref, T_Charge);
}

CALFUNCTION(MX_UINT16, FC_CAL_ADC_Sample_, (MX_UINT8 Sample_Mode))
{
	return MX_RE_ADC_Sample(Sample_Mode);
}

CALFUNCTION(void, FC_CAL_ADC_Disable_, (void))
{
	MX_RE_ADC_Disable();
}


#ifdef MX_ADC_TOUCH

#warning "ADC Touch not yet supported on this device"

#endif // MX_ADC_TOUCH


