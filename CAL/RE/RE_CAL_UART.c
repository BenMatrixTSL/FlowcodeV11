// CRC: 3DA5483D3EF86CFE38B5E3C960DE4A45C92EDF6345F3C98BC8ED35F9620BF849A6E1FDD5F2D6CC03036D4DB6EC6522DDE1AAA3F9717AFC52EAF54DB39CA65553D40765EF942CB299A9B11F738DF98E154CBC1ACA8C1DF081AE839C7ACB1E955758AE6FC2C0F8B23D32F4CC4B4108DBB81F57029A7DFC3ED12F6B61663A0A2769F936AC079C3D24D33A698A10302AFC15ADB354E50FA8506B4E861AD6334516BB3C812A96556EBB62549D34A0D5AD11F33DFAD8EC4D8E149504931ECB3EBBAF1FEBB01580860D39A1B68A65FD090A6D6B4C68FB27E1809948
// REVISION: 3.0
// GUID: 4EC27DB5-E039-4277-86A8-736DEC8ECA13
// DATE: 01\12\2026
// DIR: CAL\RE\RE_CAL_UART.c
/*********************************************************************
 *                  Flowcode CAL UART File
 *
 * File: RE_CAL_UART.c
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
 * 230316 | BR | Created
 * 301126 |    | Rewritten for Renesas RA on the FSP device header
 */

/*
 * Renesas RA (RA4M1 / Arduino Uno R4) UART CAL - same API as STARM_CAL_UART.c
 *
 *  Channel 0  : software (bit-banged) UART on any two GPIO pins.
 *  Channel 1+ : hardware SCIn in asynchronous mode, polled. The SCI instance comes
 *               from the chip definition name token (MX_UART_NAME_X = SCI0, SCI1,
 *               SCI2 or SCI9 on RA4M1) -> R_SCIn from the FSP device header.
 *
 * Register sequences follow the Renesas FSP driver r_sci_uart.c (BSD-3):
 *  - R_SCI_UART_Open / r_sci_uart_config_set / r_sci_uart_baud_set for init order
 *  - R_SCI_UART_BaudCalculate for the BRR / CKS / BGDM / ABCS / ABCSE / MDDR search
 *  - R_SCI_UART_BaudSet for changing the bit rate on an open channel
 *  - sci_uart_eri_isr for receive error recovery (dummy RDR read, clear ORER/FER/PER)
 * Interrupts are not supported on RE yet: reception is polled, the interrupt macros
 * compile but are never connected to a vector.
 *
 * Bit timing for the software UART uses the free running 1 ms SysTick (CPU clock,
 * see system_ra4m1.c) so that the bit edges do not drift with call overhead.
 */


#ifndef MX_UART_SW_DEFS
	#define MX_UART_SW_DEFS

	//Kept for STARM compatibility. The RE software UART times bits from the SysTick
	//counter so no fiddle factor is needed; SW_OFFSET only feeds the range check below.
	#define SW_OFFSET				(1)
#endif


#ifndef MX_RE_UART_SHARED
	#define MX_RE_UART_SHARED

	//Baud rate table used by UpdateBaud (index 0..8, same as STARM)
	static const MX_UINT32 RE_UART_BaudTable[9] = {1200, 2400, 4800, 9600, 19200, 38400, 57600, 115200, 250000};

	//SCI bits (vendor names from the FSP device header)
	#define RE_UART_SSR_TDRE		R_SCI0_SSR_TDRE_Msk
	#define RE_UART_SSR_RDRF		R_SCI0_SSR_RDRF_Msk
	#define RE_UART_SSR_ORER		R_SCI0_SSR_ORER_Msk
	#define RE_UART_SSR_FER			R_SCI0_SSR_FER_Msk
	#define RE_UART_SSR_PER			R_SCI0_SSR_PER_Msk
	#define RE_UART_SSR_TEND		R_SCI0_SSR_TEND_Msk
	#define RE_UART_SSR_ERR			(RE_UART_SSR_ORER | RE_UART_SSR_FER | RE_UART_SSR_PER)
	#define RE_UART_SCR_TE			R_SCI0_SCR_TE_Msk
	#define RE_UART_SCR_RE			R_SCI0_SCR_RE_Msk
	#define RE_UART_SEMR_BAUD_MASK	(R_SCI0_SEMR_BGDM_Msk | R_SCI0_SEMR_ABCS_Msk | R_SCI0_SEMR_ABCSE_Msk | R_SCI0_SEMR_BRME_Msk)

	//r_sci_uart.c: SCI_UART_SCMR_DEFAULT_VALUE, SCI_UART_FCR_DEFAULT_VALUE, SCI_UART_DCCR_DEFAULT_VALUE
	#define RE_UART_SCMR_DEFAULT	(0xF2U)
	#define RE_UART_FCR_DEFAULT		(0xF800U)
	#define RE_UART_DCCR_DEFAULT	(0x40U)

	//Result of the baud rate search
	typedef struct
	{
		MX_UINT8 brr;
		MX_UINT8 cks;
		MX_UINT8 mddr;
		MX_UINT8 semr;			//BGDM / ABCS / ABCSE / BRME bits
		MX_UINT32 err_ppm;		//absolute bit rate error in parts per million
	} RE_UART_BaudSetting;

	//Divisor table from r_sci_uart.c (g_async_baud / g_div_coefficient):
	//{BGDM, ABCS, ABCSE, CKS(n), coefficient}. Bit rate = PCLK / (coefficient * (BRR + 1)).
	static const MX_UINT16 RE_UART_DivTable[13][5] =
	{
		{0, 0, 1, 0, 6},
		{1, 1, 0, 0, 8},
		{1, 0, 0, 0, 16},
		{0, 0, 1, 1, 24},
		{0, 0, 0, 0, 32},
		{1, 0, 0, 1, 64},
		{0, 0, 1, 2, 96},
		{0, 0, 0, 1, 128},
		{1, 0, 0, 2, 256},
		{0, 0, 1, 3, 384},
		{0, 0, 0, 2, 512},
		{1, 0, 0, 3, 1024},
		{0, 0, 0, 3, 2048}
	};

	//Bit rate error in ppm for PCLK * M / 256 / (coefficient * (BRR + 1))
	static MX_UINT32 RE_UART_BaudErr(MX_UINT32 pclk, MX_UINT32 baud, MX_UINT32 coef, MX_UINT32 brr, MX_UINT32 m)
	{
		uint64_t num = (uint64_t)pclk * m;
		uint64_t den = (uint64_t)256U * coef * (brr + 1U);
		uint64_t want = (uint64_t)baud * den;
		uint64_t diff = (num > want) ? (num - want) : (want - num);

		return (MX_UINT32)((diff * 1000000ULL) / want);
	}

	/*
	 * Find the setting with the lowest bit rate error, as R_SCI_UART_BaudCalculate does:
	 *  pass 0 uses the 16 base clock divisors (ABCS = ABCSE = 0), pass 1 (8 / 6 base clocks,
	 *  ABCS / ABCSE) is only tried when pass 0 is worse than 2 %.
	 *  For each divisor the plain BRR (nearest value) and every BRR with bit rate modulation
	 *  (MDDR 128..255, SEMR.BRME = 1) are evaluated. Ties keep the earlier candidate, so the
	 *  unmodulated setting wins unless modulation is strictly better.
	 */
	static void RE_UART_BaudCalc(MX_UINT32 pclk, MX_UINT32 baud, RE_UART_BaudSetting *s)
	{
		MX_UINT32 pass, i, coef, q, brr, m, err;

		s->brr = 0xFF;
		s->cks = 3;
		s->mddr = 0xFF;
		s->semr = 0;
		s->err_ppm = 0xFFFFFFFFUL;

		if (baud == 0)
			return;

		for (pass = 0; (pass < 2) && (s->err_ppm > 20000UL); pass++)
		{
			for (i = 0; i < 13; i++)
			{
				if ((RE_UART_DivTable[i][1] | RE_UART_DivTable[i][2]) != pass)
					continue;

				coef = RE_UART_DivTable[i][4];
				q = pclk / (coef * baud);				//BRR + 1 with the rate at or above target
				if ((q == 0) || (q > 256U))
					continue;

				//Unmodulated: try BRR + 1 = q and q + 1 (rounding either way)
				for (brr = q - 1U; (brr <= q) && (brr <= 255U); brr++)
				{
					err = RE_UART_BaudErr(pclk, baud, coef, brr, 256U);
					if (err < s->err_ppm)
					{
						s->err_ppm = err;
						s->brr = (MX_UINT8)brr;
						s->cks = (MX_UINT8)RE_UART_DivTable[i][3];
						s->mddr = 0xFF;
						s->semr = (MX_UINT8)((RE_UART_DivTable[i][0] << R_SCI0_SEMR_BGDM_Pos) |
											 (RE_UART_DivTable[i][1] << R_SCI0_SEMR_ABCS_Pos) |
											 (RE_UART_DivTable[i][2] << R_SCI0_SEMR_ABCSE_Pos));
					}
				}

				//Modulated: MDDR = 256 * coef * baud * (BRR + 1) / PCLK must be 128..255
				brr = q - 1U;
				while (1)
				{
					m = (MX_UINT32)((((uint64_t)512U * coef * baud * (brr + 1U)) + pclk) / ((uint64_t)2U * pclk));
					if (m < 128U)
						break;
					if (m <= 255U)
					{
						err = RE_UART_BaudErr(pclk, baud, coef, brr, m);
						if (err < s->err_ppm)
						{
							s->err_ppm = err;
							s->brr = (MX_UINT8)brr;
							s->cks = (MX_UINT8)RE_UART_DivTable[i][3];
							s->mddr = (MX_UINT8)m;
							s->semr = (MX_UINT8)((RE_UART_DivTable[i][0] << R_SCI0_SEMR_BGDM_Pos) |
												 (RE_UART_DivTable[i][1] << R_SCI0_SEMR_ABCS_Pos) |
												 (RE_UART_DivTable[i][2] << R_SCI0_SEMR_ABCSE_Pos) |
												 R_SCI0_SEMR_BRME_Msk);
						}
					}
					if (brr == 0)
						break;
					brr--;
				}
			}
		}
	}

	//r_sci_uart_baud_set: BRR, SMR.CKS, MDDR, then the SEMR divisor bits. TE and RE must be 0.
	static void RE_UART_BaudApply(R_SCI0_Type *sci, MX_UINT32 baud)
	{
		RE_UART_BaudSetting s;
		MX_UINT32 bit_us;

		RE_UART_BaudCalc(RA_PCLKA_HZ, baud, &s);

		sci->BRR = s.brr;
		sci->SMR = (MX_UINT8)((sci->SMR & ~R_SCI0_SMR_CKS_Msk) | (s.cks & R_SCI0_SMR_CKS_Msk));
		sci->MDDR = s.mddr;
		sci->SEMR = (MX_UINT8)((sci->SEMR & ~RE_UART_SEMR_BAUD_MASK) | (s.semr & RE_UART_SEMR_BAUD_MASK));

		//HWM async init flow: wait at least one bit period after setting BRR before TE/RE
		//(the FSP leaves this to the time taken by the rest of R_SCI_UART_Open)
		bit_us = (1000000UL / baud) + 1U;
		delay_us(bit_us);
	}

	//Wait for the last character to leave the shift register (only if TE is set)
	static void RE_UART_TxFlush(R_SCI0_Type *sci)
	{
		if (sci->SCR & RE_UART_SCR_TE)
		{
			while ((sci->SSR & RE_UART_SSR_TEND) == 0);
		}
	}

	/*
	 * Software UART timing from SysTick (down counter, LOAD + 1 ticks = 1 ms).
	 * *ref is the SysTick value of the previous bit edge; the wait returns when 'ticks'
	 * CPU clocks have passed since then and moves *ref on by exactly 'ticks', so call
	 * overhead does not accumulate across a character.
	 */
	static void RE_UART_SW_Step(MX_UINT32 *ref, MX_UINT32 ticks)
	{
		MX_UINT32 reload = SysTick->LOAD + 1U;
		MX_UINT32 now, el;

		do
		{
			now = SysTick->VAL;
			el = (*ref >= now) ? (*ref - now) : (*ref + reload - now);
		} while (el < ticks);

		*ref = (*ref >= ticks) ? (*ref - ticks) : (*ref + reload - ticks);
	}

	static void RE_UART_SW_Wait(MX_UINT32 *ref, MX_UINT32 ticks)
	{
		MX_UINT32 half = (SysTick->LOAD + 1U) / 2U;

		while (ticks > half)		//split anything longer than half a SysTick period
		{
			RE_UART_SW_Step(ref, half);
			ticks -= half;
		}
		RE_UART_SW_Step(ref, ticks);
	}

	//Millisecond timeout tracking for Receive: counts SysTick wraps (1 ms each)
	#define RE_UART_TICK_INIT(prev, ms)		do { (prev) = SysTick->VAL; (ms) = 0; } while (0)
	#define RE_UART_TICK_POLL(prev, ms)		do { MX_UINT32 _n = SysTick->VAL; if (_n > (prev)) (ms)++; (prev) = _n; } while (0)

#endif


#define MX_RECEIVE_DELAY 	(MX_CLK_SPEED / 400000)


//Dynamic function naming based on defines and index number
#define MX_UART_CHANNEL_X	CAL_APPEND(MX_UART_CHANNEL_, MX_UART_NUM)
#define MX_UART_TX_EN_X		CAL_APPEND(MX_UART_UseTX_, MX_UART_NUM)
#define MX_UART_TX_PIN_X	CAL_APPEND(MX_UART_TX_PIN_, MX_UART_NUM)
#define MX_UART_TX_PORT_X	CAL_APPEND(MX_UART_TX_PORT_, MX_UART_NUM)
#define MX_UART_TX_TRIS_X	CAL_APPEND(MX_UART_TX_TRIS_, MX_UART_NUM)
#define MX_UART_RX_EN_X		CAL_APPEND(MX_UART_UseRX_, MX_UART_NUM)
#define MX_UART_RX_PIN_X	CAL_APPEND(MX_UART_RX_PIN_, MX_UART_NUM)
#define MX_UART_RX_PORT_X	CAL_APPEND(MX_UART_RX_PORT_, MX_UART_NUM)
#define MX_UART_RX_TRIS_X	CAL_APPEND(MX_UART_RX_TRIS_, MX_UART_NUM)
#define MX_UART_FLOWEN_X	CAL_APPEND(MX_UART_FLOWEN_, MX_UART_NUM)
#define MX_UART_CTS_PIN_X	CAL_APPEND(MX_UART_CTS_PIN_, MX_UART_NUM)
#define MX_UART_CTS_PORT_X	CAL_APPEND(MX_UART_CTS_PORT_, MX_UART_NUM)
#define MX_UART_CTS_TRIS_X	CAL_APPEND(MX_UART_CTS_TRIS_, MX_UART_NUM)
#define MX_UART_RTS_PIN_X	CAL_APPEND(MX_UART_RTS_PIN_, MX_UART_NUM)
#define MX_UART_RTS_PORT_X	CAL_APPEND(MX_UART_RTS_PORT_, MX_UART_NUM)
#define MX_UART_RTS_TRIS_X	CAL_APPEND(MX_UART_RTS_TRIS_, MX_UART_NUM)
#define MX_UART_DBITS_X		CAL_APPEND(MX_UART_DBITS_, MX_UART_NUM)
#define MX_UART_RETURN_X	CAL_APPEND(MX_UART_RETURN_, MX_UART_NUM)
#define MX_UART_ECHO_X		CAL_APPEND(MX_UART_ECHO_, MX_UART_NUM)
#define MX_UART_INT_X		CAL_APPEND(MX_UART_INT_, MX_UART_NUM)
#define MX_UART_BAUD_X		CAL_APPEND(MX_UART_BAUD_, MX_UART_NUM)
#define MX_HARD_SLOW_X		CAL_APPEND(MX_HARD_SLOW_, MX_UART_NUM)

#define MX_UART_NAME_X		CAL_APPEND(MX_UART_NAME_, MX_UART_NUM)			//UART Name - eg SCI2

#define MX_UART_HANDLE_X	CAL_APPEND(MX_UART_NUMBER_, MX_UART_NUM)
#define MX_UART_RX_VAL		CAL_APPEND(MX_UART_HANDLE_X, _RX_VAL)
#define MX_UART_IRQ_EN		CAL_APPEND(MX_UART_HANDLE_X, _IRQ_EN)
#define MX_UART_BAUDNOW		CAL_APPEND(MX_UART_HANDLE_X, _BAUD)
#define MX_UART_IRQ_X		CAL_APPEND(MX_UART_IRQ_, MX_UART_NUM)

#if (MX_UART_CHANNEL_X == 0)
	#undef MX_SOFT_BAUD_X
	#define MX_SOFT_BAUD_X ((1000000 / MX_UART_BAUD_X) - SW_OFFSET)

	#if (MX_SOFT_BAUD_X < 1)
		#error "Software UART Baud Rate Not Available At This Clock Speed"
	#endif
#else
	//Hardware SCI instance from the chip definition name token: SCI2 -> R_SCI2
	#define MX_UART_SCI_X		CAL_APPEND(R_, MX_UART_NAME_X)
	//SCI channel number from the vendor base addresses (R_SCI2_BASE -> 2)
	#ifndef RE_UART_APPEND3
		#define RE_UART_APD3(a, b, c)		a##b##c
		#define RE_UART_APPEND3(a, b, c)	RE_UART_APD3(a, b, c)
	#endif
	#define MX_UART_SCI_CH_X	((RE_UART_APPEND3(R_, MX_UART_NAME_X, _BASE) - R_SCI0_BASE) / (R_SCI1_BASE - R_SCI0_BASE))
#endif


#define UART_Delay_CAL		CAL_APPEND(FC_CAL_UART_Delay_, MX_UART_NUM)
#define UART_Send			CAL_APPEND(FC_CAL_UART_Send_, MX_UART_NUM)
#define UART_Uninit			CAL_APPEND(FC_CAL_UART_Uninit_, MX_UART_NUM)


//Component Definitions
#define UART_STATUS_LOOP	0
#define UART_STATUS_TIMEOUT	1
#define UART_STATUS_RXBYTE	2


//Interrupt Definitions - kept so that interrupt code compiles. RE has no UART
//interrupt support yet: the handler body is generated but never connected to a vector.
#if (MX_UART_INT_X == 1)

	#ifndef MX_UART_INT_DEFS
	#define MX_UART_INT_DEFS

		#define MX_UART_INT_CH1_FUNC	void MX_ISR_UART1() {
		#define MX_UART_INT_CH2_FUNC	void MX_ISR_UART2() {
		#define MX_UART_INT_CH3_FUNC	void MX_ISR_UART3() {
		#define MX_UART_INT_CH4_FUNC	void MX_ISR_UART4() {
		#define MX_UART_INT_CH5_FUNC	void MX_ISR_UART5() {
		#define MX_UART_INT_CH6_FUNC	void MX_ISR_UART6() {

		#define MX_UART_INT_FUNC_END	}

		#define MX_UART_INT_CH1_DET		1
		#define MX_UART_INT_CH2_DET		1
		#define MX_UART_INT_CH3_DET		1
		#define MX_UART_INT_CH4_DET		1
		#define MX_UART_INT_CH5_DET		1
		#define MX_UART_INT_CH6_DET		1

		#define MX_UART_INT_CH1_EN
		#define MX_UART_INT_CH2_EN
		#define MX_UART_INT_CH3_EN
		#define MX_UART_INT_CH4_EN
		#define MX_UART_INT_CH5_EN
		#define MX_UART_INT_CH6_EN

		#define MX_UART_INT_CH1_DIS
		#define MX_UART_INT_CH2_DIS
		#define MX_UART_INT_CH3_DIS
		#define MX_UART_INT_CH4_DIS
		#define MX_UART_INT_CH5_DIS
		#define MX_UART_INT_CH6_DIS

		#define MX_UART_INT_CH1_CLR
		#define MX_UART_INT_CH2_CLR
		#define MX_UART_INT_CH3_CLR
		#define MX_UART_INT_CH4_CLR
		#define MX_UART_INT_CH5_CLR
		#define MX_UART_INT_CH6_CLR

	#endif
#endif


//Function Prototypes
CALFUNCTION(void, FC_CAL_UART_Init_, (void));
CALFUNCTION(void, FC_CAL_UART_Uninit_, (void));
CALFUNCTION(void, FC_CAL_UART_Send_, (MX_UINT16 nChar));
CALFUNCTION(MX_SINT16, FC_CAL_UART_Receive_, (MX_UINT8 nTimeout));
CALFUNCTION(void, FC_CAL_UART_Delay_, (void));
CALFUNCTION(void, FC_CAL_UART_UpdateBaud_, (MX_UINT8 new_baud));


//Per instance state (MX_UART_RX_VAL / MX_UART_IRQ_EN kept from STARM for interrupt code)
MX_UINT16	MX_UART_RX_VAL, MX_UART_IRQ_EN;
MX_UINT32	MX_UART_BAUDNOW = MX_UART_BAUD_X;		//current bit rate (changed by UpdateBaud)


//Peripheral Functions
CALFUNCTION(void, FC_CAL_UART_Init_, (void))
{
	MX_UART_BAUDNOW = MX_UART_BAUD_X;

	#if (MX_UART_CHANNEL_X == 0)
		#if (MX_UART_RX_EN_X == 1)
			FC_CAL_Bit_In_DDR 	(MX_UART_RX_PORT_X, MX_UART_RX_TRIS_X, MX_UART_RX_PIN_X);		// Receive pin is a input
		#endif
		#if (MX_UART_TX_EN_X == 1)
			FC_CAL_Bit_High_DDR (MX_UART_TX_PORT_X, MX_UART_TX_TRIS_X, MX_UART_TX_PIN_X);		// Transmit pin is default high
		#endif
	#endif

	#if (MX_UART_CHANNEL_X > 0)
	{
		R_SCI0_Type *sci = MX_UART_SCI_X;
		MX_UINT8 scr = 0;
		MX_UINT8 smr = 0;
		MX_UINT8 scmr = RE_UART_SCMR_DEFAULT;

		/* Release the SCI from module stop (bsp_module_stop.h: MSTPCRB bit 31 - channel) */
		RA_MSTP_START(MSTPCRB, 31U - MX_UART_SCI_CH_X);

		/* R_SCI_UART_Open: "SCI Initialization in Asynchronous Mode" */
		sci->SCR   = 0U;
		sci->SSR   = 0U;
		sci->SIMR1 = 0U;
		sci->SIMR2 = 0U;
		sci->SIMR3 = 0U;
		sci->CDR   = 0U;
		sci->DCCR  = RE_UART_DCCR_DEFAULT;					//all RA4M1 SCI channels have DCCR
		sci->SPTR  = (MX_UINT8)(R_SCI0_SPTR_SPB2DT_Msk | R_SCI0_SPTR_SPB2IO_Msk);	//TXD idles high while TE = 0

		/* r_sci_uart_config_set */
		if ((MX_UART_SCI_CH_X == 0) || (MX_UART_SCI_CH_X == 1))
			sci->FCR = RE_UART_FCR_DEFAULT;					//SCI0/1 have a FIFO: keep it disabled

		#if (MX_UART_DBITS_X == 9)
			scmr &= (MX_UINT8)~R_SCI0_SCMR_CHR1_Msk;		//CHR1 = 0, CHR = 0: 9 bit
		#elif (MX_UART_DBITS_X == 7)
			smr |= (MX_UINT8)R_SCI0_SMR_CHR_Msk;			//CHR1 = 1, CHR = 1: 7 bit
		#endif
		sci->SMR  = smr;									//async, no parity, 1 stop bit, CKS = 0 for now
		sci->SCMR = scmr;
		sci->SPMR = 0U;										//no hardware CTS (flow control is done on GPIO)
		sci->SNFR = 0U;										//noise filter level 1 (filter itself off)
		sci->SEMR = (MX_UINT8)R_SCI0_SEMR_RXDESEL_Msk;		//start bit on falling edge (FSP default)

		/* r_sci_uart_baud_set + one bit period */
		RE_UART_BaudApply(sci, MX_UART_BAUD_X);

		/* Route the pins to the SCI. PSEL depends only on the channel (4 even / 5 odd) */
		#if (MX_UART_TX_EN_X == 1)
			RA_PinPeripheral(RA_PORT_INDEX(MX_UART_TX_PORT_X), MX_UART_TX_PIN_X, RA_PSEL_SCI(MX_UART_SCI_CH_X), 0U);
			scr |= (MX_UINT8)RE_UART_SCR_TE;
		#endif
		#if (MX_UART_RX_EN_X == 1)
			RA_PinPeripheral(RA_PORT_INDEX(MX_UART_RX_PORT_X), MX_UART_RX_PIN_X, RA_PSEL_SCI(MX_UART_SCI_CH_X), RA_PFS_PCR);	//pull-up keeps an open RX idle
			scr |= (MX_UINT8)RE_UART_SCR_RE;
		#endif

		/* Enable transmitter and receiver together. If the chip's "UART RX" interrupt has
		   already been enabled (it sets MX_UART_IRQ_EN), keep its receive interrupt on;
		   Receive then returns the byte the interrupt captured in MX_UART_RX_VAL. */
		if (MX_UART_IRQ_EN)
			scr |= (MX_UINT8)R_SCI0_SCR_RIE_Msk;
		sci->SCR = scr;
	}
	#endif

	#if (MX_UART_FLOWEN_X == 1)						//Flowcontrol enabled?
		FC_CAL_Bit_In_DDR (MX_UART_CTS_PORT_X, MX_UART_CTS_TRIS_X, MX_UART_CTS_PIN_X);	// CTS pin is a input

		#if (MX_UART_INT_X == 1)
			FC_CAL_Bit_Low_DDR (MX_UART_RTS_PORT_X, MX_UART_RTS_TRIS_X, MX_UART_RTS_PIN_X);		// RTS is ready to accept data
		#else
			FC_CAL_Bit_High_DDR (MX_UART_RTS_PORT_X, MX_UART_RTS_TRIS_X, MX_UART_RTS_PIN_X);	// RTS not ready to accept data
		#endif
	#endif

}



CALFUNCTION(void, FC_CAL_UART_Uninit_, (void))
{

	#if (MX_UART_CHANNEL_X == 0)
		#if (MX_UART_RX_EN_X == 1)
			FC_CAL_Bit_In_DDR (MX_UART_RX_PORT_X, MX_UART_RX_TRIS_X, MX_UART_RX_PIN_X);		// Receive pin is a input
		#endif
		#if (MX_UART_TX_EN_X == 1)
			FC_CAL_Bit_In_DDR (MX_UART_TX_PORT_X, MX_UART_TX_TRIS_X, MX_UART_TX_PIN_X);		// Transmit pin is default high
		#endif
	#endif

	#if (MX_UART_CHANNEL_X > 0)
	{
		R_SCI0_Type *sci = MX_UART_SCI_X;

		/* R_SCI_UART_Close: finish the last character, SCR = 0, module stop */
		if ((R_MSTP->MSTPCRB & (1UL << (31U - MX_UART_SCI_CH_X))) == 0)
		{
			RE_UART_TxFlush(sci);
			sci->SCR = 0U;
		}

		/* Pins back to GPIO inputs (the _DDR macro clears PMR / PSEL) */
		#if (MX_UART_TX_EN_X == 1)
			FC_CAL_Bit_In_DDR (MX_UART_TX_PORT_X, MX_UART_TX_TRIS_X, MX_UART_TX_PIN_X);
		#endif
		#if (MX_UART_RX_EN_X == 1)
			FC_CAL_Bit_In_DDR (MX_UART_RX_PORT_X, MX_UART_RX_TRIS_X, MX_UART_RX_PIN_X);
		#endif

		RA_MSTP_STOP(MSTPCRB, 31U - MX_UART_SCI_CH_X);

		MX_UART_IRQ_EN = 0;
	}
	#endif

	#if (MX_UART_FLOWEN_X == 1)										//Flowcontrol enabled?
		FC_CAL_Bit_In_DDR (MX_UART_CTS_PORT_X, MX_UART_CTS_TRIS_X, MX_UART_CTS_PIN_X);		// CTS pin is a input
		FC_CAL_Bit_In_DDR (MX_UART_RTS_PORT_X, MX_UART_RTS_TRIS_X, MX_UART_RTS_PIN_X);		// RTS not ready to accept data
	#endif
}



CALFUNCTION(void, FC_CAL_UART_Send_, (MX_UINT16 nChar))
{
	#if (MX_UART_TX_EN_X == 1)

		#if (MX_UART_FLOWEN_X == 1)
			while (FC_CAL_Bit_In(MX_UART_CTS_PORT_X, MX_UART_CTS_PIN_X) != 0);	// Wait until CTS is low
		#endif

		#if (MX_UART_CHANNEL_X == 0)													// Software UART TX
		{
			MX_UINT8 idx;
			MX_UINT32 bit = (SystemCoreClock + (MX_UART_BAUDNOW / 2U)) / MX_UART_BAUDNOW;	// CPU clocks per bit
			MX_UINT32 ref = SysTick->VAL;

			FC_CAL_Bit_Low(MX_UART_TX_PORT_X, MX_UART_TX_PIN_X);					// Send Start bit
			RE_UART_SW_Wait(&ref, bit);
			for (idx = 0; idx < MX_UART_DBITS_X; idx++)
			{
				if (nChar & 0x01)														// Mask off data bit
					FC_CAL_Bit_High(MX_UART_TX_PORT_X, MX_UART_TX_PIN_X);
				else
					FC_CAL_Bit_Low(MX_UART_TX_PORT_X, MX_UART_TX_PIN_X);
				RE_UART_SW_Wait(&ref, bit);
				nChar = nChar >> 1;														// Move to next data bit
			}
			FC_CAL_Bit_High(MX_UART_TX_PORT_X, MX_UART_TX_PIN_X);					// Send Stop bit
			RE_UART_SW_Wait(&ref, bit);
		}
		#endif

		#if (MX_UART_CHANNEL_X > 0)
		{
			R_SCI0_Type *sci = MX_UART_SCI_X;

			if ((sci->SCR & RE_UART_SCR_TE) == 0)			// Not initialised (or module stopped)
				return;

			while ((sci->SSR & RE_UART_SSR_TDRE) == 0);		// Wait for room in TDR

			#if (MX_UART_DBITS_X == 9)
				sci->TDRHL = (MX_UINT16)(nChar | 0xFE00U);	// 9 bit: unused upper bits written as 1 (r_sci_uart.c)
			#else
				sci->TDR = (MX_UINT8)nChar;
			#endif
		}
		#endif

	#endif

}


CALFUNCTION(MX_SINT16, FC_CAL_UART_Receive_, (MX_UINT8 nTimeout))
{
	#if (MX_UART_RETURN_X == 1)
		MX_UINT16 retVal = 512;
	#else
		MX_UINT8 retVal = 255;
	#endif

	#if (MX_UART_RX_EN_X == 1)

		MX_UINT8 bWaitForever = 0;
		MX_UINT32 tPrev;
		MX_UINT16 msCount;

		if (nTimeout == 255)
			bWaitForever = 1;

		#if (MX_UART_FLOWEN_X == 1)
			#if (MX_UART_INT_X == 0)
				FC_CAL_Bit_Low (MX_UART_RTS_PORT_X, MX_UART_RTS_PIN_X);			// Ready to accept data
			#endif
		#endif

		#if (MX_UART_CHANNEL_X == 0)
		{
			MX_UINT8 rxStatus = UART_STATUS_LOOP;
			MX_UINT8 idx;
			MX_UINT32 bit = (SystemCoreClock + (MX_UART_BAUDNOW / 2U)) / MX_UART_BAUDNOW;	// CPU clocks per bit
			MX_UINT32 ref;

			RE_UART_TICK_INIT(tPrev, msCount);

			while (rxStatus == UART_STATUS_LOOP)
			{
				if (FC_CAL_Bit_In(MX_UART_RX_PORT_X, MX_UART_RX_PIN_X) == 0)	//Test for start bit
				{
					ref = SysTick->VAL;
					rxStatus = UART_STATUS_RXBYTE;
				}
				else if (bWaitForever == 0)
				{
					RE_UART_TICK_POLL(tPrev, msCount);
					if (msCount >= nTimeout)								//nTimeout ms (0 = check once)
						rxStatus = UART_STATUS_TIMEOUT;
				}
			}

			if (rxStatus == UART_STATUS_RXBYTE)
			{
				retVal = 0;
				RE_UART_SW_Wait(&ref, bit + (bit / 2U));					//Middle of data bit 0

				for (idx = 0; idx < MX_UART_DBITS_X; idx++)
				{
					if (FC_CAL_Bit_In(MX_UART_RX_PORT_X, MX_UART_RX_PIN_X))
						retVal = retVal | (0x01 << idx);

					RE_UART_SW_Wait(&ref, bit);								//Middle of next bit (last: stop bit)
				}

				#if (MX_UART_ECHO_X == 1)
					UART_Send(retVal);
				#endif
			}
		}
		#endif


		#if (MX_UART_CHANNEL_X > 0)
		{
			R_SCI0_Type *sci = MX_UART_SCI_X;
			MX_UINT8 ssr;
			MX_UINT16 data;

			if (MX_UART_IRQ_EN)
			{
				retVal = MX_UART_RX_VAL;
			}
			else if (sci->SCR & RE_UART_SCR_RE)
			{
				RE_UART_TICK_INIT(tPrev, msCount);

				while (1)
				{
					ssr = sci->SSR;

					if (ssr & RE_UART_SSR_ERR)
					{
						/* sci_uart_eri_isr: read RDR, then clear the error flags so reception restarts */
						#if (MX_UART_DBITS_X == 9)
							data = sci->RDRHL & 0x1FFU;
						#else
							data = sci->RDR;
						#endif
						sci->SSR = (MX_UINT8)(sci->SSR & ~RE_UART_SSR_ERR);

						#if (MX_UART_RETURN_X == 1)
							if (ssr & RE_UART_SSR_FER)
								retVal = 0x400;								//Framing Error Flag
							else if (ssr & RE_UART_SSR_ORER)
								retVal = 0x800;								//Overrun Error Flag
							else
								retVal = 0xC00;								//Parity / other
						#else
							if ((ssr & (RE_UART_SSR_FER | RE_UART_SSR_PER)) == 0)
							{
								retVal = (MX_UINT8)data;					//Overrun only: RDR still holds a good byte
								#if (MX_UART_ECHO_X == 1)
									UART_Send(retVal);
								#endif
							}
							else
								retVal = 255;
						#endif
						break;
					}
					else if (ssr & RE_UART_SSR_RDRF)
					{
						#if (MX_UART_DBITS_X == 9)
							retVal = sci->RDRHL & 0x1FFU;					//Reading RDR clears RDRF
						#else
							retVal = sci->RDR;
						#endif
						#if (MX_UART_ECHO_X == 1)
							UART_Send(retVal);
						#endif
						break;
					}

					if (bWaitForever == 0)
					{
						RE_UART_TICK_POLL(tPrev, msCount);
						if (msCount >= nTimeout)							//Timeout: retVal keeps 512 / 255
							break;
					}
				}
			}
		}
		#endif

		#if (MX_UART_FLOWEN_X == 1)
			#if (MX_UART_INT_X == 0)
				FC_CAL_Bit_High(MX_UART_RTS_PORT_X, MX_UART_RTS_PIN_X);		//not ready to accept data
			#endif
		#endif

	#endif

	return (retVal);
}


CALFUNCTION(void, FC_CAL_UART_Delay_, (void))
{
  #if (MX_UART_CHANNEL_X == 0)

	//One bit period at the current software baud rate
	MX_UINT32 ref = SysTick->VAL;
	RE_UART_SW_Wait(&ref, (SystemCoreClock + (MX_UART_BAUDNOW / 2U)) / MX_UART_BAUDNOW);
	MX_CLEAR_WATCHDOG;

  #endif
}


CALFUNCTION(void, FC_CAL_UART_UpdateBaud_, (MX_UINT8 new_baud))
{
	//Baud Rates
	/*
	0 - 1200
	1 - 2400
	2 - 4800
	3 - 9600
	4 - 19200
	5 - 38400
	6 - 57600
	7 - 115200
	8 - 250000
	*/

	if (new_baud > 8)
		return;

	MX_UART_BAUDNOW = RE_UART_BaudTable[new_baud];		//Software channel picks this up on the next character

	#if (MX_UART_CHANNEL_X > 0)
	{
		R_SCI0_Type *sci = MX_UART_SCI_X;
		MX_UINT8 scr;

		if ((R_MSTP->MSTPCRB & (1UL << (31U - MX_UART_SCI_CH_X))) != 0)
			return;										//Not initialised: Init will use MX_UART_BAUD_X

		/* R_SCI_UART_BaudSet: TE/RE off, new BRR/CKS/MDDR/SEMR, restore SCR */
		RE_UART_TxFlush(sci);
		scr = sci->SCR;
		sci->SCR = (MX_UINT8)(scr & ~(RE_UART_SCR_TE | RE_UART_SCR_RE | R_SCI0_SCR_RIE_Msk | R_SCI0_SCR_TIE_Msk | R_SCI0_SCR_TEIE_Msk));
		RE_UART_BaudApply(sci, MX_UART_BAUDNOW);
		sci->SCR = (MX_UINT8)(scr & ~(R_SCI0_SCR_TIE_Msk | R_SCI0_SCR_TEIE_Msk));
	}
	#endif

}

