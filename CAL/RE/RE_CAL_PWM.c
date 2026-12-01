// CRC: 3DA5483D3EF86CFE38B5E3C960DE4A45B7FD41E515EDCEC6890426BB6770E40B245638F146D24C057FFB0C7C1A93D1CEE1AAA3F9717AFC52EAF54DB39CA65553D40765EF942CB299A9B11F738DF98E153EDB11CE44FF4E5CBC92615DC580CB54660F78F7F3BC664195013C47264B9E69FD7125E2CAE62CEAED8604E323F7745AA26D676C637A8B249C247C4B613739594B3DB29D34D74E8C161CA62A14C5D9B5B4A566F654BF1646549D34A0D5AD11F313D16689E6E9203074CAE15A52917A63FF81C6189157DBB168F76F09E69EFC60247D7D36043FD9DE
// REVISION: 3.0
// GUID: 667A2C9C-DCA7-4B79-909A-6EB96C6DE458
// DATE: 01\12\2026
// DIR: CAL\RE\RE_CAL_PWM.c
/*********************************************************************
 *                  Flowcode CAL PWM File
 *
 * File: RE_CAL_PWM.c
 *
 * (c) 2016 Matrix Multimedia Ltd.
 * http://www.matrixmultimedia.com
 *
 * Software License Agreement
 *
 * The software supplied herewith by Matrix Multimedia Ltd (the
 * 'Company') for its Flowcode graphical programming language is
 * intended and supplied to you, the Company's customer, for use
 * solely and exclusively on the Company's products. The software
 * is owned by the Company, and is protected under applicable
 * copyright laws. All rights are reserved. Any use in violation
 * of the foregoing restrictions may subject the user to criminal
 * sanctions under applicable laws, as well as to civil liability
 * for the breach of the terms and conditions of this licence.
 *
 * THIS SOFTWARE IS PROVIDED IN AN 'AS IS' CONDITION. NO WARRANTIES,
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
 * 141116 | SK | Created
 * 301126 |    | Rewritten for Renesas RA on the FSP device header
 */

/*
 * Renesas RA PWM on the GPT (General PWM Timer), saw-wave PWM mode.
 *
 * Register sequences follow the Renesas FSP driver ra/fsp/src/r_gpt/r_gpt.c
 * (gpt_hardware_initialize, R_GPT_PeriodSet, R_GPT_DutyCycleSet,
 * gpt_calculate_duty_cycle, gpt_gtior_calculate, R_GPT_Close).
 *
 * Chip definition: <pwm remappable='2'> with <out name='GPTn_CHA|GPTn_CHB'>.
 * The cal_pwm component splits the out name at the first '_' and skips
 * "_CH", generating (STARM style):
 *      #define MX_PWM_NAME_1    GPT1       -> R_GPT1, GPT channel 1
 *      #define MX_PWM_NUMBER_1  B          -> output GTIOC1B
 *      #define MX_PWM_PORT_1    portb      (pin selected from port0/pin0..)
 *      #define MX_PWM_PIN_1     4
 * MX_PWM_AF_x and MX_PWM_CLOCK_x are generated too but not used: on RA the
 * pin function (PSEL) depends only on the peripheral and is RA_PSEL_GPT.
 *
 * API semantics follow STARM_CAL_PWM.c:
 *  ChangePeriod(period, prescaler): GTPR = period (cycle = period + 1 counts)
 *      counted at PCLKD / prescaler, prescaler 1/4/16/64/256/1024 (any other
 *      value uses the next larger divider).
 *  SetDuty8Bit / SetDuty10Bit(duty): output high for 'duty' counts of each
 *      cycle (raw count, like the STM32 CCR). 0 = always low,
 *      >= period + 1 = always high.
 *  Two outputs on the same GPT (A and B) share the period and prescaler, as two
 *  channels on one STM32 TIM do: ChangePeriod on either changes both.
 */

#ifndef MX_HAL_PWM_MODULE_INCLUDED
	#define MX_HAL_PWM_MODULE_INCLUDED
#endif

//Dynamic function naming based on defines and index number
#define MX_PWM_PIN_X		CAL_APPEND(MX_PWM_PIN_, MX_PWM_NUM)
#define MX_PWM_TYPE_X		CAL_APPEND(MX_PWM_TYPE_, MX_PWM_NUM)
#define MX_PWM_PORT_X		CAL_APPEND(MX_PWM_PORT_, MX_PWM_NUM)
#define MX_PWM_TRIS_X		CAL_APPEND(MX_PWM_TRIS_, MX_PWM_NUM)
#define MX_PWM_CHANNEL_X	CAL_APPEND(MX_PWM_CHANNEL_, MX_PWM_NUM)

#define MX_PWM_AF_X			CAL_APPEND(MX_PWM_AF_, MX_PWM_NUM)
#define MX_PWM_NAME_X		CAL_APPEND(MX_PWM_NAME_, MX_PWM_NUM)
#define MX_PWM_CLOCK_X		CAL_APPEND(MX_PWM_CLOCK_, MX_PWM_NUM)
#define MX_PWM_NUMBER_X		CAL_APPEND(MX_PWM_NUMBER_, MX_PWM_NUM)

//RA specific: GPT register block, GPT channel number, output (0 = GTIOCnA, 1 = GTIOCnB)
#define MX_PWM_GPT_X		CAL_APPEND(R_, MX_PWM_NAME_X)
#define MX_PWM_GPTCH_X		CAL_APPEND(RA_PWM_CH_, MX_PWM_NAME_X)
#define MX_PWM_OUT_X		CAL_APPEND(RA_PWM_OUT_, MX_PWM_NUMBER_X)


#ifndef MX_RE_PWM_SHARED
#define MX_RE_PWM_SHARED

	//GPT name token -> channel number
	#define RA_PWM_CH_GPT0		0U
	#define RA_PWM_CH_GPT1		1U
	#define RA_PWM_CH_GPT2		2U
	#define RA_PWM_CH_GPT3		3U
	#define RA_PWM_CH_GPT4		4U
	#define RA_PWM_CH_GPT5		5U
	#define RA_PWM_CH_GPT6		6U
	#define RA_PWM_CH_GPT7		7U
	#define RA_PWM_CH_GPT8		8U
	#define RA_PWM_CH_GPT9		9U
	#define RA_PWM_MAX_CH		10U

	//Output token (from "GPTn_CHA" / "GPTn_CHB") -> 0 = GTIOCnA, 1 = GTIOCnB
	#define RA_PWM_OUT_A		0U
	#define RA_PWM_OUT_B		1U

	//GTWP key (FSP GPT_PRV_GTWP_RESET_VALUE / GPT_PRV_GTWP_WRITE_PROTECT)
	#define RA_GPT_GTWP_UNLOCK	(0xA5UL << R_GPT0_GTWP_PRKEY_Pos)
	#define RA_GPT_GTWP_LOCK	(RA_GPT_GTWP_UNLOCK | R_GPT0_GTWP_WP_Msk)

	//GTIOA/GTIOB: initial low, high at cycle end, low at compare match
	//(FSP GPT_PRV_GTIO_LOW_COMPARE_MATCH_HIGH_CYCLE_END, used for TIMER_MODE_PWM)
	#define RA_GPT_GTIO_PWM		(0x09UL)

	//GTUDDTYC.OADTY/OBDTY (FSP gpt_duty_cycle_mode_t)
	#define RA_GPT_DTY_REG		(0UL)
	#define RA_GPT_DTY_0		(2UL)
	#define RA_GPT_DTY_100		(3UL)

	//GTCCR[] indices: memory order is A, B, C, E, D, F (FSP GPT_PRV_GTCCRx).
	//Buffer for GTCCRA is GTCCRC (index 2), for GTCCRB is GTCCRE (index 3).
	#define RA_GPT_CCR_BUF(out)	(2U + (out))

	//GTBER: single buffer for GTPR, GTCCRA, GTCCRB (FSP GPT_PRV_GTBER_BUFFER_ENABLE_FORCE_TRANSFER without CCRSWT)
	#define RA_GPT_GTBER_PWM	((1UL << R_GPT0_GTBER_PR_Pos) | (1UL << R_GPT0_GTBER_CCRB_Pos) | (1UL << R_GPT0_GTBER_CCRA_Pos))

	//Per output GTIOR / GTUDDTYC field helpers
	#define RA_GPT_GTIOR_SHIFT(out)		((out) ? R_GPT0_GTIOR_GTIOB_Pos : R_GPT0_GTIOR_GTIOA_Pos)
	#define RA_GPT_GTIOR_MASK(out)		((out) ? (R_GPT0_GTIOR_GTIOB_Msk | R_GPT0_GTIOR_OBE_Msk | R_GPT0_GTIOR_OBDFLT_Msk | R_GPT0_GTIOR_OBHLD_Msk) \
										       : (R_GPT0_GTIOR_GTIOA_Msk | R_GPT0_GTIOR_OAE_Msk | R_GPT0_GTIOR_OADFLT_Msk | R_GPT0_GTIOR_OAHLD_Msk))
	#define RA_GPT_GTIOR_OE(out)		((out) ? R_GPT0_GTIOR_OBE_Msk : R_GPT0_GTIOR_OAE_Msk)
	#define RA_GPT_DTY_SHIFT(out)		((out) ? R_GPT0_GTUDDTYC_OBDTY_Pos : R_GPT0_GTUDDTYC_OADTY_Pos)
	#define RA_GPT_DTY_MASK(out)		((out) ? R_GPT0_GTUDDTYC_OBDTY_Msk : R_GPT0_GTUDDTYC_OADTY_Msk)

	//GPT0/GPT1 are 32-bit (GPT32), GPT2..GPT7 16-bit (GPT16) on RA4M1 (BSP_FEATURE_GPT_32BIT_CHANNEL_MASK = 0x03)
	#define RA_GPT_MAX_COUNTS(ch)		(((ch) <= 1U) ? 0xFFFFFFFFUL : 0x10000UL)

	//Shared state: GPT channels set up by this CAL, and the duty requested for each output
	static MX_UINT16 ra_pwm_open_mask = 0;
	static MX_UINT32 ra_pwm_duty[RA_PWM_MAX_CH][2];

	//Prescaler value -> GTCR.TPCS (0../1, 1../4, 2../16, 3../64, 4../256, 5../1024).
	//FSP: TPCS = timer_source_div_t >> BSP_FEATURE_GPT_TPCS_SHIFT, divider = 4^TPCS on RA4M1.
	static MX_UINT32 RA_PWM_Tpcs(MX_UINT32 prescaler)
	{
		MX_UINT32 tpcs = 0;
		while ((tpcs < 5U) && ((1UL << (2U * tpcs)) < prescaler))
			tpcs++;
		return tpcs;
	}

	//Release module stop and initialise the GPT for saw-wave PWM, outputs off,
	//period 256 counts at PCLKD/1 (FSP gpt_hardware_initialize).
	static void RA_PWM_Open(R_GPT0_Type *gpt, MX_UINT32 ch)
	{
		if (ra_pwm_open_mask & (1U << ch))
			return;
		ra_pwm_open_mask |= (MX_UINT16)(1U << ch);
		ra_pwm_duty[ch][0] = 0;
		ra_pwm_duty[ch][1] = 0;

		//R_BSP_MODULE_START(FSP_IP_GPT, ch): RA4M1 GPT0-1 = MSTPCRD.MSTPD5, GPT2-7 = MSTPCRD.MSTPD6
		//(bsp_module_stop.h with BSP_FEATURE_GPT_MSTP_MSTPD5_MAX_CH = 1)
		if (ch <= 1U)
			RA_MSTP_START(MSTPCRD, 5U);
		else
			RA_MSTP_START(MSTPCRD, 6U);

		gpt->GTWP  = RA_GPT_GTWP_UNLOCK;
		gpt->GTCR  = 0;									//Stop, saw-wave mode (MD = 0), PCLKD/1
		gpt->GTST  = 0;
		gpt->GTCNT = 0;

		//No hardware start/stop/clear/count/capture sources (gpt_hardware_events_disable)
		gpt->GTSSR   = 0;
		gpt->GTPSR   = 0;
		gpt->GTCSR   = 0;
		gpt->GTUPSR  = 0;
		gpt->GTDNSR  = 0;
		gpt->GTICASR = 0;
		gpt->GTICBSR = 0;

		gpt->GTPBR = 255;
		gpt->GTPR  = 255;
		gpt->GTCCR[RA_GPT_CCR_BUF(0)] = 0;
		gpt->GTCCR[RA_GPT_CCR_BUF(1)] = 0;

		gpt->GTINTAD = 0;
		gpt->GTDTCR  = 0;

		//Buffer GTPR, GTCCRA, GTCCRB and force the buffers through now
		gpt->GTBER = RA_GPT_GTBER_PWM | R_GPT0_GTBER_CCRSWT_Msk;
		gpt->GTIOR = 0;									//Both outputs disabled until enabled

		//Both outputs 0% until a duty is set; count up (set UD+UDF then clear UDF)
		gpt->GTUDDTYC = (RA_GPT_DTY_0 << R_GPT0_GTUDDTYC_OADTY_Pos) | (RA_GPT_DTY_0 << R_GPT0_GTUDDTYC_OBDTY_Pos) |
						R_GPT0_GTUDDTYC_UDF_Msk | R_GPT0_GTUDDTYC_UD_Msk;
		gpt->GTUDDTYC = (RA_GPT_DTY_0 << R_GPT0_GTUDDTYC_OADTY_Pos) | (RA_GPT_DTY_0 << R_GPT0_GTUDDTYC_OBDTY_Pos) |
						R_GPT0_GTUDDTYC_UD_Msk;
		gpt->GTWP = RA_GPT_GTWP_LOCK;
	}

	//Write the compare buffer / forced duty for one output (FSP R_GPT_DutyCycleSet).
	//Call with the GPT unlocked. The pin goes low one count after the compare match
	//when buffer operation is used, so GTCCR = duty - 1 gives 'duty' counts high.
	static void RA_PWM_WriteDuty(R_GPT0_Type *gpt, MX_UINT32 ch, MX_UINT32 out)
	{
		MX_UINT32 duty = ra_pwm_duty[ch][out];
		MX_UINT32 period = gpt->GTPBR;					//Cycle = GTPBR + 1 counts
		MX_UINT32 mode = RA_GPT_DTY_REG;
		MX_UINT32 gtuddtyc;

		if (duty == 0)
			mode = RA_GPT_DTY_0;
		else if ((period == 0xFFFFFFFFUL) || (duty > period))
			mode = RA_GPT_DTY_100;
		else
			gpt->GTCCR[RA_GPT_CCR_BUF(out)] = duty - 1U;

		gtuddtyc = gpt->GTUDDTYC & ~(RA_GPT_DTY_MASK(out) | R_GPT0_GTUDDTYC_UDF_Msk);
		gpt->GTUDDTYC = gtuddtyc | (mode << RA_GPT_DTY_SHIFT(out));

		//Timer stopped: no cycle end to transfer the buffer, so force it
		if ((gpt->GTCR & R_GPT0_GTCR_CST_Msk) == 0)
			gpt->GTBER = RA_GPT_GTBER_PWM | R_GPT0_GTBER_CCRSWT_Msk;
	}

	static void RA_PWM_SetDuty(R_GPT0_Type *gpt, MX_UINT32 ch, MX_UINT32 out, MX_UINT32 duty)
	{
		RA_PWM_Open(gpt, ch);
		ra_pwm_duty[ch][out] = duty;
		gpt->GTWP = RA_GPT_GTWP_UNLOCK;
		RA_PWM_WriteDuty(gpt, ch, out);
		gpt->GTWP = RA_GPT_GTWP_LOCK;
	}

	//Set the shared period (GTPR = period, cycle = period + 1 counts) and divider of one GPT
	//(FSP R_GPT_PeriodSet). TPCS may only change while the counter is stopped.
	static void RA_PWM_SetPeriod(R_GPT0_Type *gpt, MX_UINT32 ch, MX_UINT32 period, MX_UINT32 tpcs)
	{
		MX_UINT32 running;

		RA_PWM_Open(gpt, ch);
		gpt->GTWP = RA_GPT_GTWP_UNLOCK;
		running = gpt->GTCR & R_GPT0_GTCR_CST_Msk;

		if (running && (((gpt->GTCR & R_GPT0_GTCR_TPCS_Msk) >> R_GPT0_GTCR_TPCS_Pos) == tpcs))
		{
			//Same clock: buffered, takes effect at the next cycle end without a glitch
			gpt->GTPBR = period;
		}
		else
		{
			gpt->GTCR &= ~R_GPT0_GTCR_CST_Msk;
			gpt->GTCR = (gpt->GTCR & ~R_GPT0_GTCR_TPCS_Msk) | (tpcs << R_GPT0_GTCR_TPCS_Pos);
			gpt->GTPBR = period;
			gpt->GTPR  = period;
			gpt->GTCNT = 0;
		}

		//Re-evaluate both outputs against the new period (0% / 100% / compare)
		RA_PWM_WriteDuty(gpt, ch, 0);
		RA_PWM_WriteDuty(gpt, ch, 1);

		if (running)
			gpt->GTCR |= R_GPT0_GTCR_CST_Msk;
		gpt->GTWP = RA_GPT_GTWP_LOCK;
	}

	//Enable / disable one output's GTIOR field. GTIOR is only changed with the counter
	//stopped; if the other output keeps running it is restarted straight away.
	static void RA_PWM_Output(R_GPT0_Type *gpt, MX_UINT32 ch, MX_UINT32 out, MX_UINT8 enable)
	{
		MX_UINT32 gtior;

		RA_PWM_Open(gpt, ch);
		gpt->GTWP = RA_GPT_GTWP_UNLOCK;
		gpt->GTCR &= ~R_GPT0_GTCR_CST_Msk;

		gtior = gpt->GTIOR & ~RA_GPT_GTIOR_MASK(out);
		if (enable)
		{
			//FSP gpt_gtior_calculate: OxE = 1, stop level low (OxDFLT = 0, initial level bit 4 = 0)
			gtior |= (RA_GPT_GTIO_PWM << RA_GPT_GTIOR_SHIFT(out)) | RA_GPT_GTIOR_OE(out);
			gpt->GTBER = RA_GPT_GTBER_PWM | R_GPT0_GTBER_CCRSWT_Msk;
		}
		gpt->GTIOR = gtior;

		//Count while either output is enabled
		if (gtior & (R_GPT0_GTIOR_OAE_Msk | R_GPT0_GTIOR_OBE_Msk))
			gpt->GTCR |= R_GPT0_GTCR_CST_Msk;
		gpt->GTWP = RA_GPT_GTWP_LOCK;
	}

	//Frequency in Hz -> smallest divider whose period fits the counter, 50% duty
	static void RA_PWM_SetFrequency(R_GPT0_Type *gpt, MX_UINT32 ch, MX_UINT32 out, MX_UINT32 frequency)
	{
		MX_UINT32 tpcs = 0;
		MX_UINT32 counts;

		if (frequency == 0)
			frequency = 1;

		counts = RA_PCLKD_HZ / frequency;
		while ((tpcs < 5U) && (counts > RA_GPT_MAX_COUNTS(ch)))
		{
			tpcs++;
			counts = (RA_PCLKD_HZ >> (2U * tpcs)) / frequency;
		}
		if (counts > RA_GPT_MAX_COUNTS(ch))
			counts = RA_GPT_MAX_COUNTS(ch);
		if (counts < 2U)
			counts = 2U;

		RA_PWM_Open(gpt, ch);
		ra_pwm_duty[ch][out] = counts >> 1;
		RA_PWM_SetPeriod(gpt, ch, counts - 1U, tpcs);
	}

#endif


CALFUNCTION(void, FC_CAL_PWM_ChangePeriod_, (MX_UINT16 FCL_PERIOD, MX_UINT16 FCL_PRESCALER));
CALFUNCTION(void, FC_CAL_PWM_Disable_, (void));
CALFUNCTION(void, FC_CAL_PWM_SetDuty8Bit_, (MX_UINT8 FCL_DUTY));
CALFUNCTION(void, FC_CAL_PWM_Enable_, (void));
CALFUNCTION(void, FC_CAL_PWM_SetDuty10Bit_, (MX_UINT16 FCL_DUTY));
CALFUNCTION(void, FC_CAL_PWM_ChangeFrequency_, (MX_UINT32 FCL_FREQUENCY));
CALFUNCTION(void, FC_CAL_PWM_SetDutyFloat_, (MX_FLOAT FCL_DUTY));


CALFUNCTION(void, FC_CAL_PWM_Enable_, (void))
{
	RA_PWM_Output(MX_PWM_GPT_X, MX_PWM_GPTCH_X, MX_PWM_OUT_X, 1);

	//Route the pin to GTIOCnA/GTIOCnB
	RA_PinPeripheral(RA_PORT_INDEX(MX_PWM_PORT_X), MX_PWM_PIN_X, RA_PSEL_GPT, 0);
}

CALFUNCTION(void, FC_CAL_PWM_Disable_, (void))
{
	//Pin back to GPIO input, as STARM does
	RA_PinGPIO(RA_PORT_INDEX(MX_PWM_PORT_X), MX_PWM_PIN_X);

	//Output off; the GPT stops when neither of its outputs is enabled
	RA_PWM_Output(MX_PWM_GPT_X, MX_PWM_GPTCH_X, MX_PWM_OUT_X, 0);
}

CALFUNCTION(void, FC_CAL_PWM_ChangePeriod_, (MX_UINT16 FCL_PERIOD, MX_UINT16 FCL_PRESCALER))
{
	RA_PWM_SetPeriod(MX_PWM_GPT_X, MX_PWM_GPTCH_X, FCL_PERIOD, RA_PWM_Tpcs(FCL_PRESCALER));
}

CALFUNCTION(void, FC_CAL_PWM_SetDuty8Bit_, (MX_UINT8 FCL_DUTY))
{
	RA_PWM_SetDuty(MX_PWM_GPT_X, MX_PWM_GPTCH_X, MX_PWM_OUT_X, FCL_DUTY);
}

CALFUNCTION(void, FC_CAL_PWM_SetDuty10Bit_, (MX_UINT16 FCL_DUTY))
{
	RA_PWM_SetDuty(MX_PWM_GPT_X, MX_PWM_GPTCH_X, MX_PWM_OUT_X, FCL_DUTY);
}

//Not in STARM: declared by cal_pwm for every target (ESP32 uses them). Frequency in Hz, 50% duty.
CALFUNCTION(void, FC_CAL_PWM_ChangeFrequency_, (MX_UINT32 FCL_FREQUENCY))
{
	RA_PWM_SetFrequency(MX_PWM_GPT_X, MX_PWM_GPTCH_X, MX_PWM_OUT_X, FCL_FREQUENCY);
}

//Not in STARM: duty as a percentage 0.0 to 100.0 of the current period
CALFUNCTION(void, FC_CAL_PWM_SetDutyFloat_, (MX_FLOAT FCL_DUTY))
{
	MX_UINT32 counts;

	RA_PWM_Open(MX_PWM_GPT_X, MX_PWM_GPTCH_X);
	counts = MX_PWM_GPT_X->GTPBR;

	if (FCL_DUTY <= 0.0f)
		counts = 0;
	else if (FCL_DUTY >= 100.0f)
		counts = 0xFFFFFFFFUL;							//>= period + 1: 100%
	else
		counts = (MX_UINT32)((((MX_FLOAT)counts + 1.0f) * FCL_DUTY / 100.0f) + 0.5f);

	RA_PWM_SetDuty(MX_PWM_GPT_X, MX_PWM_GPTCH_X, MX_PWM_OUT_X, counts);
}

