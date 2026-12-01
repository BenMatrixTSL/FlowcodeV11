// CRC: 3DA5483D3EF86CFE38B5E3C960DE4A45DA4053CE0815800009A2BE47CCFBF3759A66A2BA1661F17A474E873DCF461361E1AAA3F9717AFC52EAF54DB39CA65553D40765EF942CB299A9B11F738DF98E15072601E81FC0A1A76F7C178AD17C171050D6338B03818802F57A5C1768FCD6FF229A9434381E07A79E5D2E41F0D704A41F823D8EB05829DA3FFF6237F38908D073FEC4E890BC2B7D4C2D8D5F9B4626EB0D5A5F465F025AE6549D34A0D5AD11F35F1B623BDE19DAC8157432CDBAF3A5CD18E4BE7270BB3A96ACA9CE2DF1EA8436E42CFE37638C9748
// REVISION: 3.0
// GUID: 3AC1F934-B570-4A3F-8079-D2EBCBC5CCBC
// DATE: 01\12\2026
// DIR: CAL\RE\RE_CAL_I2C.c
/*********************************************************************
 *                  Flowcode CAL I2C File
 *
 * File: RE_CAL_I2C.c
 *
 * (c) 2011 Matrix Multimedia Ltd.
 * http://www.matrixmultimedia.com
 *
 * Software License Agreement
 *
 * The software supplied herewith by Matrix Multimedia Ltd (the
 * "Company") for its Flowcode graphical programming language is
 * intended and supplied to you, the Company's customer, for use
 * solely and exclusively on the Company's products. The software
 * is owned by the Company, and is protected under applicable
 * copyright laws. All rights are reserved. Any use in violation
 * of the foregoing restrictions may subject the user to criminal
 * sanctions under applicable laws, as well as to civil liability
 * for the breach of the terms and conditions of this licence.
 *
 * THIS SOFTWARE IS PROVIDED IN AN "AS IS" CONDITION. NO WARRANTIES,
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
 * 230911 | BR | Created
 * 050312 | BR | Updated to v5.1 CAL Schema
 * 030713 | LM | Standard API calls
 * 260914 | LM | Changes to Slave macro API
 * 220118 | LM | Add transaction functions
 * 060219 | LM | Add hardware support
 * 301126 |    | Rewritten for Renesas RA on the FSP device header
 */

/*
 * Renesas RA I2C
 *
 *  MX_I2C_CHANNEL_X == 0 : software (bit-banged) master, as STARM.
 *  MX_I2C_CHANNEL_X  > 0 : RIIC hardware master, polled.
 *
 * The RIIC unit (IIC0 / IIC1) is taken from the chip definition name token
 * MX_I2C_NAME_X (IIC0, IIC1). If that is not defined it is derived from the
 * SCL pin (RA4M1: SCL0 = P400 / P408 / P204, SCL1 = P100 / P205).
 *
 * Register sequences follow the Renesas FSP driver ra/fsp/src/r_iic_master/
 * r_iic_master.c (iic_master_open_hw_master, iic_master_run_hw_master,
 * iic_master_rxi_read_data, iic_master_tei_master, iic_master_err_master),
 * converted from interrupt driven to polled byte-at-a-time operation.
 *
 * Reception uses ICMR3.RDRFS = 1 so that SCL is held low after the 8th clock
 * of every received byte until ACKBT is written. That lets RxByte(Last) choose
 * ACK or NACK for the byte it is reading, which the Flowcode byte API needs.
 * ICMR3.WAIT = 1 then holds SCL low after the 9th clock so that a stop can be
 * requested before the final ICDRR read releases the bus.
 */

#define MX_I2C_CHANNEL_X		CAL_APPEND(MX_I2C_CHANNEL_, MX_I2C_NUM)
#define MX_I2C_SDA_PIN_X		CAL_APPEND(MX_I2C_SDA_PIN_, MX_I2C_NUM)
#define MX_I2C_SDA_PORT_X		CAL_APPEND(MX_I2C_SDA_PORT_, MX_I2C_NUM)
#define MX_I2C_SDA_TRIS_X		CAL_APPEND(MX_I2C_SDA_TRIS_, MX_I2C_NUM)
#define MX_I2C_SCL_PIN_X		CAL_APPEND(MX_I2C_SCL_PIN_, MX_I2C_NUM)
#define MX_I2C_SCL_PORT_X		CAL_APPEND(MX_I2C_SCL_PORT_, MX_I2C_NUM)
#define MX_I2C_SCL_TRIS_X		CAL_APPEND(MX_I2C_SCL_TRIS_, MX_I2C_NUM)
#define MX_I2C_BMODE_X			CAL_APPEND(MX_I2C_BMODE_, MX_I2C_NUM)
#define MX_I2C_BAUD_X			CAL_APPEND(MX_I2C_BAUD_, MX_I2C_NUM)
#define MX_I2C_INT_X			CAL_APPEND(MX_I2C_INT_, MX_I2C_NUM)
#define MX_I2C_STOPDEL_X		CAL_APPEND(MX_I2C_STOPDEL_, MX_I2C_NUM)
#define MX_I2C_CLKSTRCH_X		CAL_APPEND(MX_I2C_CLOCKSTRETCHING_, MX_I2C_NUM)


/**************************************************
	Shared definitions (once for all instances)
**************************************************/

#ifndef RE_CAL_I2C_SHARED
#define RE_CAL_I2C_SHARED

	// RIIC unit from the chip definition name token (value = unit + 1, 0 = not named)
	#define RA_I2C_ID_IIC0				1
	#define RA_I2C_ID_IIC1				2
	#define RA_I2C_ID_IIC2				3

	// Bit rate parameters - FSP configurator defaults (r_iic_master "Rise Time", "Fall Time", "Duty Cycle")
	#ifndef RA_I2C_RISE_NS
		#define RA_I2C_RISE_NS			120U
	#endif
	#ifndef RA_I2C_FALL_NS
		#define RA_I2C_FALL_NS			120U
	#endif
	#ifndef RA_I2C_DUTY_PCT
		#define RA_I2C_DUTY_PCT			50U
	#endif
	#define RA_I2C_NF_STAGES			1U			// ICMR3.NF = 0 -> single stage digital noise filter

	// Polling limit for every hardware wait (roughly 20..30 ms at 48 MHz)
	#ifndef RA_I2C_TIMEOUT
		#define RA_I2C_TIMEOUT			100000UL
	#endif

	// ICFER: NFE | NACKE | NALE | MALE (+ SCLE). FSP uses 0x77, which also sets TMOE. The
	// hardware SCL timeout is left off here because the Flowcode byte API may legitimately
	// hold SCL low between calls for longer than the RIIC timeout; software timeouts are used.
	#define RA_I2C_ICFER_INIT			((uint8_t)(R_IIC0_ICFER_SCLE_Msk | R_IIC0_ICFER_NFE_Msk | R_IIC0_ICFER_NACKE_Msk | \
										 R_IIC0_ICFER_NALE_Msk | R_IIC0_ICFER_MALE_Msk))

	#define RA_I2C_ICSR2_ERR			((uint8_t)(R_IIC0_ICSR2_NACKF_Msk | R_IIC0_ICSR2_AL_Msk | R_IIC0_ICSR2_TMOF_Msk))

	// Per-instance transfer state bits
	#define RA_I2C_ST_ADDR				0x01		// next TxByte is the address byte after (re)start
	#define RA_I2C_ST_RX				0x02		// master receive mode
	#define RA_I2C_ST_RXFIRST			0x04		// dummy ICDRR read still needed to clock the first byte
	#define RA_I2C_ST_STOPREQ			0x08		// stop already requested by RxByte(Last)
	#define RA_I2C_ST_RESET				0x10		// RIIC was reset after an error, bus already released


	// Wait until (reg & mask) != 0 (want = 1) or == 0 (want = 0). Returns 1 on success, 0 on timeout.
	static MX_UINT8 RA_I2C_Wait(volatile uint8_t *reg, uint8_t mask, uint8_t want)
	{
		MX_UINT32 t = RA_I2C_TIMEOUT;
		while (((*reg & mask) ? 1U : 0U) != want)
		{
			if (--t == 0U)
				return 0;
		}
		return 1;
	}


	// Bit rate calculation as done by the FSP configurator for r_iic_master (also used by the
	// Zephyr RA IIC driver, calc_iic_ctrl_clock_setting):
	//   rate = (PCLKB >> CKS) / ((BRH + BRL) + 2 * k + edge)
	//   k    = 3 + nf when CKS = 0, else 2 + nf
	//   edge = (PCLKB >> CKS) * (tr + tf)
	// The smallest CKS that gives BRH + BRL <= 62 with both <= 31 is used.
	static void RA_I2C_CalcRate(MX_UINT32 pclk, MX_UINT32 rate, MX_UINT8 *cks, MX_UINT8 *brl, MX_UINT8 *brh)
	{
		MX_UINT32 div, add, edge, ceil_cnt, total, h;
		MX_UINT32 min_brh = RA_I2C_NF_STAGES + 1U;
		MX_UINT8 c;

		if (rate == 0U)
			rate = 100000U;

		// Default to the slowest setting (requested rate below the range)
		*cks = 7; *brl = 31; *brh = 31;

		for (c = 0; c <= 7; c++)
		{
			add  = (c == 0) ? (3U + RA_I2C_NF_STAGES) : (2U + RA_I2C_NF_STAGES);
			div  = pclk >> c;
			edge = ((div / 1000U) * (RA_I2C_RISE_NS + RA_I2C_FALL_NS)) / 1000000U;
			ceil_cnt = (div + rate - 1U) / rate;

			if (ceil_cnt < (edge + (2U * add) + (2U * min_brh)))
			{
				if (c == 0)
				{
					// Requested rate above the range - use the fastest setting
					*cks = 0; *brl = (MX_UINT8)min_brh; *brh = (MX_UINT8)min_brh;
					return;
				}
				continue;
			}

			total = ceil_cnt - edge - (2U * add);
			if (total > 62U)
				continue;

			h = (total * RA_I2C_DUTY_PCT) / 100U;
			if (h < min_brh)
				h = min_brh;

			if ((h < 32U) && ((total - h) < 32U))
			{
				*cks = c;
				*brh = (MX_UINT8)h;
				*brl = (MX_UINT8)(total - h);
				return;
			}
		}
	}


	// RIIC initial settings - FSP iic_master_open_hw_master()
	static void RA_I2C_HwSetup(R_IIC0_Type *iic, MX_UINT32 baud)
	{
		MX_UINT8 cks, brl, brh;

		RA_I2C_CalcRate(RA_PCLKB_HZ, baud, &cks, &brl, &brh);

		iic->ICCR1 = 0;																// S1: ICE = 0, pins inactive
		iic->ICCR1 = (uint8_t)R_IIC0_ICCR1_IICRST_Msk;									// S2: IIC reset
		RA_I2C_Wait(&iic->ICCR1, (uint8_t)R_IIC0_ICCR1_IICRST_Msk, 1);
		iic->ICCR1 = (uint8_t)(R_IIC0_ICCR1_ICE_Msk | R_IIC0_ICCR1_IICRST_Msk);		// S3: internal reset

		// S4: registers. Bits 7..5 of ICBRL / ICBRH must be written as 1.
		iic->ICBRL = (uint8_t)(0xE0U | brl);
		iic->ICBRH = (uint8_t)(0xE0U | brh);
		iic->ICMR1 = (uint8_t)(R_IIC0_ICMR1_BCWP_Msk | ((cks & 0x07U) << R_IIC0_ICMR1_CKS_Pos));
		iic->ICMR2 = (uint8_t)(R_IIC0_ICMR2_TMOH_Msk | R_IIC0_ICMR2_TMOL_Msk);		// long timeout mode, SDDL = 0
		iic->ICMR3 = 0;																// NF = 1 stage, RDRFS = 0, WAIT = 0
		iic->ICFER = RA_I2C_ICFER_INIT;
		iic->ICSER = 0;																// no slave address matching
		iic->ICIER = 0;																// polled

		// S5: release IIC reset, SOWP = SCLO = SDAO = 1
		iic->ICCR1 = (uint8_t)(R_IIC0_ICCR1_ICE_Msk | R_IIC0_ICCR1_SOWP_Msk | R_IIC0_ICCR1_SCLO_Msk | R_IIC0_ICCR1_SDAO_Msk | \
							   R_IIC0_ICCR1_SCLI_Msk | R_IIC0_ICCR1_SDAI_Msk);
	}


	// ICMR3.ACKBT is write protected by ACKWP (FSP r_iic_master)
	static void RA_I2C_SetAckBit(R_IIC0_Type *iic, MX_UINT8 nack)
	{
		iic->ICMR3_b.ACKWP = 1;
		iic->ICMR3_b.ACKBT = nack ? 1 : 0;
		iic->ICMR3_b.ACKWP = 0;
	}


	// Issue a stop and tidy the receive settings. Returns 1 if the stop was seen.
	static MX_UINT8 RA_I2C_HwStop(R_IIC0_Type *iic, MX_UINT8 state, MX_UINT32 baud)
	{
		MX_UINT8 ok;

		if (state & RA_I2C_ST_RESET)
			return 0;

		if (!(state & RA_I2C_ST_STOPREQ))
		{
			iic->ICSR2 &= (uint8_t)~R_IIC0_ICSR2_STOP_Msk;
			iic->ICCR2 = (uint8_t)R_IIC0_ICCR2_SP_Msk;
			// In receive mode a pending ICDRR read holds SCL low; a dummy read lets the stop out
			if (iic->ICSR2 & R_IIC0_ICSR2_RDRF_Msk)
			{
				volatile uint8_t dummy = iic->ICDRR;
				(void)dummy;
			}
		}

		ok = RA_I2C_Wait(&iic->ICSR2, (uint8_t)R_IIC0_ICSR2_STOP_Msk, 1);

		iic->ICSR2 &= (uint8_t)~(R_IIC0_ICSR2_NACKF_Msk | R_IIC0_ICSR2_STOP_Msk);
		iic->ICMR3_b.WAIT = 0;
		iic->ICMR3_b.RDRFS = 0;
		RA_I2C_SetAckBit(iic, 0);

		if (!ok)
			RA_I2C_HwSetup(iic, baud);			// bus stuck - internal reset (FSP abort sequence)

		return ok;
	}

#endif	// RE_CAL_I2C_SHARED


/**************************************************
	Per-instance definitions
**************************************************/

#if (MX_I2C_CHANNEL_X > 0)
	#define MX_I2C_NAME_X			CAL_APPEND(MX_I2C_NAME_, MX_I2C_NUM)

	// RIIC unit for this instance (redefined for every instance)
	#undef MX_I2C_UNIT_X
	#if   ((CAL_APPEND(RA_I2C_ID_, MX_I2C_NAME_X) + 0) == RA_I2C_ID_IIC0)
		#define MX_I2C_UNIT_X		0U
	#elif ((CAL_APPEND(RA_I2C_ID_, MX_I2C_NAME_X) + 0) == RA_I2C_ID_IIC1)
		#define MX_I2C_UNIT_X		1U
	#elif ((CAL_APPEND(RA_I2C_ID_, MX_I2C_NAME_X) + 0) == RA_I2C_ID_IIC2)
		#define MX_I2C_UNIT_X		2U
	#else
		// No name token: RA4M1 SCL0 is on P400 / P408 / P204, SCL1 on P100 / P205
		#define MX_I2C_UNIT_X		(((RA_PORT_INDEX(MX_I2C_SCL_PORT_X) == 4U) || \
									  ((RA_PORT_INDEX(MX_I2C_SCL_PORT_X) == 2U) && (MX_I2C_SCL_PIN_X == 4))) ? 0U : 1U)
	#endif

	#undef MX_I2C_REG_X
	#define MX_I2C_REG_X			((R_IIC0_Type *)((uint32_t)R_IIC0_BASE + ((MX_I2C_UNIT_X) * (R_IIC1_BASE - R_IIC0_BASE))))

	// IIC module stop bit: MSTPCRB bit (9 - channel) (FSP bsp_module_stop.h BSP_MSTP_BIT_FSP_IP_IIC)
	#undef MX_I2C_MSTP_X
	#define MX_I2C_MSTP_X			(9U - (MX_I2C_UNIT_X))

	// Two SCL periods in microseconds, used to let the 9th clock finish before a stop
	#undef MX_I2C_HWBIT_US_X
	#define MX_I2C_HWBIT_US_X		((2000000UL / (MX_I2C_BAUD_X)) + 1UL)

	#define MX_I2C_STATE_X			CAL_APPEND(MX_I2C_STATE_, MX_I2C_NUM)
	MX_UINT8 MX_I2C_STATE_X = 0;
#else
	//I2C Timeout - Avoids any blocking delays
	#define MX_I2C_TIMEOUT_X		CAL_APPEND(MX_I2C_TIMEOUT_, MX_I2C_NUM)
	MX_UINT16 MX_I2C_TIMEOUT_X;
#endif

//Function Prototypes
CALFUNCTION(void, FC_CAL_I2C_Master_Init_, (void));
CALFUNCTION(void, FC_CAL_I2C_Master_Uninit_, (void));
CALFUNCTION(void, FC_CAL_I2C_Master_Start_, (void));
CALFUNCTION(void, FC_CAL_I2C_Master_Restart_, (void));
CALFUNCTION(void, FC_CAL_I2C_Master_Stop_, (void));
CALFUNCTION(MX_UINT8, FC_CAL_I2C_Master_TxByte_, (MX_UINT8 Data));
CALFUNCTION(MX_UINT8, FC_CAL_I2C_Master_RxByte_, (MX_UINT8 Last));

CALFUNCTION(void, FC_CAL_I2C_Slave_Init_, (MX_UINT8 Address, MX_UINT8 Mask));
CALFUNCTION(void, FC_CAL_I2C_Slave_Uninit_, (void));
CALFUNCTION(MX_UINT8, FC_CAL_I2C_Slave_TxByte_, (MX_UINT8 Data));
CALFUNCTION(MX_UINT8, FC_CAL_I2C_Slave_RxByte_, (MX_UINT8 Last));
CALFUNCTION(MX_UINT8, FC_CAL_I2C_Slave_Status_, (void));

CALFUNCTION(MX_UINT8, FC_CAL_I2C_Transaction_Init_,   (MX_UINT8 SlaveAddress));
CALFUNCTION(MX_UINT16, FC_CAL_I2C_Transaction_Read_,   (MX_UINT8* Buffer, MX_UINT16 Size, MX_UINT16 Length));
CALFUNCTION(MX_UINT16, FC_CAL_I2C_Transaction_Write_,  (MX_UINT8* Buffer, MX_UINT16 Size, MX_UINT16 Length));
CALFUNCTION(void,     FC_CAL_I2C_Transaction_Uninit_, (void));



//If software channel is enabled then define bit delay.
#if (MX_I2C_CHANNEL_X == 0)
  #ifndef MX_I2C_SW_DEL
	#undef MX_I2C_SW_BAUD
	#undef MX_I2C_DELAY
	#define MX_I2C_SW_BAUD	((500000 / MX_I2C_BAUD_X)-1)

	#if (MX_I2C_SW_BAUD < 1)
		#define MX_I2C_DELAY	delay_us(1);
	#else
		#define MX_I2C_DELAY	delay_us(MX_I2C_SW_BAUD);
	#endif

  #endif
#endif


CALFUNCTION(void, FC_CAL_I2C_Master_Init_, (void))
{
	#if (MX_I2C_CHANNEL_X == 0)															//Use Master I2C Software
		FC_CAL_Bit_In_DDR(MX_I2C_SDA_PORT_X, MX_I2C_SDA_TRIS_X, MX_I2C_SDA_PIN_X);		//Configure SDA as Input
		FC_CAL_Bit_In_DDR(MX_I2C_SCL_PORT_X, MX_I2C_SCL_TRIS_X, MX_I2C_SCL_PIN_X);		//Configure SCL as Input
		FC_CAL_Port_SetPullUp__x(MX_I2C_SDA_PORT_X, MX_I2C_SDA_PIN_X, 1);				//Weak internal pull-ups (as Arduino Wire)
		FC_CAL_Port_SetPullUp__x(MX_I2C_SCL_PORT_X, MX_I2C_SCL_PIN_X, 1);
	#else																				//Use Master I2C Hardware (RIIC)
		R_IIC0_Type *iic = MX_I2C_REG_X;

		RA_MSTP_START(MSTPCRB, MX_I2C_MSTP_X);											//R_BSP_MODULE_START(FSP_IP_IIC, ch)

		//Pins: IIC function, open drain, pull-up, middle drive (Arduino Wire: PULLUP | DRIVE_MID | IIC)
		RA_PinPeripheral(RA_PORT_INDEX(MX_I2C_SCL_PORT_X), MX_I2C_SCL_PIN_X, RA_PSEL_IIC, RA_PFS_NCODR | RA_PFS_PCR | RA_PFS_DSCR_MID);
		RA_PinPeripheral(RA_PORT_INDEX(MX_I2C_SDA_PORT_X), MX_I2C_SDA_PIN_X, RA_PSEL_IIC, RA_PFS_NCODR | RA_PFS_PCR | RA_PFS_DSCR_MID);

		RA_I2C_HwSetup(iic, MX_I2C_BAUD_X);
		MX_I2C_STATE_X = 0;
	#endif
}

CALFUNCTION(void, FC_CAL_I2C_Master_Uninit_, (void))
{
	#if (MX_I2C_CHANNEL_X == 0)															//Use Master I2C Software
		FC_CAL_Bit_In_DDR(MX_I2C_SDA_PORT_X, MX_I2C_SDA_TRIS_X, MX_I2C_SDA_PIN_X);		//Configure SDA as Input
		FC_CAL_Bit_In_DDR(MX_I2C_SCL_PORT_X, MX_I2C_SCL_TRIS_X, MX_I2C_SCL_PIN_X);		//Configure SCL as Input
	#else
		R_IIC0_Type *iic = MX_I2C_REG_X;

		iic->ICIER = 0;
		iic->ICCR1 = 0;																	//ICE = 0: SCL / SDA released
		RA_MSTP_STOP(MSTPCRB, MX_I2C_MSTP_X);											//R_BSP_MODULE_STOP(FSP_IP_IIC, ch)

		RA_PinGPIO(RA_PORT_INDEX(MX_I2C_SDA_PORT_X), MX_I2C_SDA_PIN_X);					//Back to GPIO inputs
		RA_PinGPIO(RA_PORT_INDEX(MX_I2C_SCL_PORT_X), MX_I2C_SCL_PIN_X);
		FC_CAL_Bit_In_DDR(MX_I2C_SDA_PORT_X, MX_I2C_SDA_TRIS_X, MX_I2C_SDA_PIN_X);
		FC_CAL_Bit_In_DDR(MX_I2C_SCL_PORT_X, MX_I2C_SCL_TRIS_X, MX_I2C_SCL_PIN_X);
		MX_I2C_STATE_X = 0;
	#endif
}

CALFUNCTION(void, FC_CAL_I2C_Master_Start_, (void))
{
	#if (MX_I2C_CHANNEL_X == 0)															//Use Master I2C Software
		FC_CAL_Bit_In_DDR(MX_I2C_SCL_PORT_X, MX_I2C_SCL_TRIS_X, MX_I2C_SCL_PIN_X);		//Make Sure SCL is Set
		FC_CAL_Bit_In_DDR(MX_I2C_SDA_PORT_X, MX_I2C_SDA_TRIS_X, MX_I2C_SDA_PIN_X);		//Make Sure SDA is Set
		MX_I2C_DELAY;																	//Small Delay
		FC_CAL_Bit_Low_DDR(MX_I2C_SDA_PORT_X, MX_I2C_SDA_TRIS_X, MX_I2C_SDA_PIN_X);		//Clear SDA
		MX_I2C_DELAY;																	//Small Delay
		FC_CAL_Bit_Low_DDR(MX_I2C_SCL_PORT_X, MX_I2C_SCL_TRIS_X, MX_I2C_SCL_PIN_X);		//Clear SCL
	#else
		R_IIC0_Type *iic = MX_I2C_REG_X;

		//Still bus master (e.g. Transaction_Write without stop): issue a repeated start instead
		if ((iic->ICCR2 & (R_IIC0_ICCR2_MST_Msk | R_IIC0_ICCR2_BBSY_Msk)) == (R_IIC0_ICCR2_MST_Msk | R_IIC0_ICCR2_BBSY_Msk))
		{
			if (!(iic->ICSR2 & RA_I2C_ICSR2_ERR) && !(MX_I2C_STATE_X & (RA_I2C_ST_RX | RA_I2C_ST_STOPREQ | RA_I2C_ST_RESET)))
			{
				CALFUNCTION( , FC_CAL_I2C_Master_Restart_, ());
				return;
			}
			RA_I2C_HwStop(iic, MX_I2C_STATE_X, MX_I2C_BAUD_X);					//Finish the suspended transfer first
		}

		//Clear flags left by a previous (failed) transfer
		iic->ICSR2 &= (uint8_t)~(RA_I2C_ICSR2_ERR | R_IIC0_ICSR2_START_Msk | R_IIC0_ICSR2_STOP_Msk);

		//Wait for the bus to be free (FSP iic_master_run_hw_master); reset the RIIC if it stays busy
		if (!RA_I2C_Wait(&iic->ICCR2, (uint8_t)R_IIC0_ICCR2_BBSY_Msk, 0))
			RA_I2C_HwSetup(iic, MX_I2C_BAUD_X);

		//Set the response as ACK
		RA_I2C_SetAckBit(iic, 0);

		iic->ICCR2 = (uint8_t)R_IIC0_ICCR2_ST_Msk;										//Start condition request
		if (!RA_I2C_Wait(&iic->ICSR2, (uint8_t)(R_IIC0_ICSR2_START_Msk | R_IIC0_ICSR2_AL_Msk), 1) ||
			(iic->ICSR2 & R_IIC0_ICSR2_AL_Msk))
		{
			RA_I2C_HwSetup(iic, MX_I2C_BAUD_X);											//Arbitration lost / no start - reset
			MX_I2C_STATE_X = RA_I2C_ST_RESET;
			return;
		}
		iic->ICSR2 &= (uint8_t)~R_IIC0_ICSR2_START_Msk;
		MX_I2C_STATE_X = RA_I2C_ST_ADDR;
	#endif
}

CALFUNCTION(void, FC_CAL_I2C_Master_Restart_, (void))
{
	#if (MX_I2C_CHANNEL_X == 0)															//Use Master I2C Software
		FC_CAL_Bit_In_DDR(MX_I2C_SDA_PORT_X, MX_I2C_SDA_TRIS_X, MX_I2C_SDA_PIN_X);		//Set SDA High
		MX_I2C_DELAY;
		FC_CAL_Bit_In_DDR(MX_I2C_SCL_PORT_X, MX_I2C_SCL_TRIS_X, MX_I2C_SCL_PIN_X);		//Set SCL High
		MX_I2C_DELAY;
		FC_CAL_Bit_Low_DDR(MX_I2C_SDA_PORT_X, MX_I2C_SDA_TRIS_X, MX_I2C_SDA_PIN_X);		//Set SDA Low
		MX_I2C_DELAY;
		FC_CAL_Bit_Low_DDR(MX_I2C_SCL_PORT_X, MX_I2C_SCL_TRIS_X, MX_I2C_SCL_PIN_X);		//Set SCL Low
	#else
		R_IIC0_Type *iic = MX_I2C_REG_X;

		//Restart after a write: TxByte has already waited for TEND so SCL is held low (FSP tei_master)
		iic->ICMR3_b.WAIT = 0;
		iic->ICMR3_b.RDRFS = 0;
		RA_I2C_SetAckBit(iic, 0);
		iic->ICSR2 &= (uint8_t)~R_IIC0_ICSR2_START_Msk;
		iic->ICCR2 = (uint8_t)R_IIC0_ICCR2_RS_Msk;										//Restart condition request
		if (!RA_I2C_Wait(&iic->ICSR2, (uint8_t)(R_IIC0_ICSR2_START_Msk | R_IIC0_ICSR2_AL_Msk), 1) ||
			(iic->ICSR2 & R_IIC0_ICSR2_AL_Msk))
		{
			RA_I2C_HwSetup(iic, MX_I2C_BAUD_X);
			MX_I2C_STATE_X = RA_I2C_ST_RESET;
			return;
		}
		iic->ICSR2 &= (uint8_t)~R_IIC0_ICSR2_START_Msk;
		MX_I2C_STATE_X = RA_I2C_ST_ADDR;
	#endif
}

CALFUNCTION(void, FC_CAL_I2C_Master_Stop_, (void))
{
	#if (MX_I2C_CHANNEL_X == 0)															//Use Master I2C Software
		FC_CAL_Bit_Low_DDR(MX_I2C_SCL_PORT_X, MX_I2C_SCL_TRIS_X, MX_I2C_SCL_PIN_X);		//Set SCL Low
		FC_CAL_Bit_Low_DDR(MX_I2C_SDA_PORT_X, MX_I2C_SDA_TRIS_X, MX_I2C_SDA_PIN_X);		//Set SDA Low
		MX_I2C_DELAY;
		FC_CAL_Bit_In_DDR(MX_I2C_SCL_PORT_X, MX_I2C_SCL_TRIS_X, MX_I2C_SCL_PIN_X);		//Set SCL High
		MX_I2C_DELAY;
		FC_CAL_Bit_In_DDR(MX_I2C_SDA_PORT_X, MX_I2C_SDA_TRIS_X, MX_I2C_SDA_PIN_X);		//Set SDA High
	#else
		RA_I2C_HwStop(MX_I2C_REG_X, MX_I2C_STATE_X, MX_I2C_BAUD_X);
		MX_I2C_STATE_X = 0;
	#endif

	#if (MX_I2C_STOPDEL_X == 1)
  	  delay_ms(10);		//Wait before reusing the I2C BUS -  avoids lockup problem exibited on some PICs
	#endif
}

CALFUNCTION(MX_UINT8, FC_CAL_I2C_Master_TxByte_, (MX_UINT8 Data))
{
	#if (MX_I2C_CHANNEL_X == 0)															//Use Master I2C Software
		MX_UINT8 bit_mask;
		MX_UINT8 local_ack = 0;
		for(bit_mask=0x80;bit_mask;bit_mask=bit_mask>>1)
		{
			if(Data & bit_mask)
			{
				FC_CAL_Bit_In_DDR(MX_I2C_SDA_PORT_X, MX_I2C_SDA_TRIS_X, MX_I2C_SDA_PIN_X);	//Set SDA High
			}
			else
			{
				FC_CAL_Bit_Low_DDR(MX_I2C_SDA_PORT_X, MX_I2C_SDA_TRIS_X, MX_I2C_SDA_PIN_X);	//Set SDA Low
			}
			MX_I2C_DELAY;
			FC_CAL_Bit_In_DDR(MX_I2C_SCL_PORT_X, MX_I2C_SCL_TRIS_X, MX_I2C_SCL_PIN_X);		//Set SCL High
			MX_I2C_DELAY;

			#if (MX_I2C_CLKSTRCH_X == 1)
				MX_I2C_TIMEOUT_X = 0xFFFF;
				while (FC_CAL_Bit_In(MX_I2C_SCL_PORT_X, MX_I2C_SCL_PIN_X) == 0 && MX_I2C_TIMEOUT_X--);		//Wait for the clock to go high - Clock stretching.
			#endif

			FC_CAL_Bit_Low_DDR(MX_I2C_SCL_PORT_X, MX_I2C_SCL_TRIS_X, MX_I2C_SCL_PIN_X);		//Set SCL Low
		}
		FC_CAL_Bit_In_DDR(MX_I2C_SDA_PORT_X, MX_I2C_SDA_TRIS_X, MX_I2C_SDA_PIN_X);			//Set SDA High
		MX_I2C_DELAY;
		FC_CAL_Bit_In_DDR(MX_I2C_SCL_PORT_X, MX_I2C_SCL_TRIS_X, MX_I2C_SCL_PIN_X);			//Set SCL High
		MX_I2C_DELAY;
		FC_CAL_Bit_In_DDR(MX_I2C_SDA_PORT_X, MX_I2C_SDA_TRIS_X, MX_I2C_SDA_PIN_X);
		if (FC_CAL_Bit_In(MX_I2C_SDA_PORT_X, MX_I2C_SDA_PIN_X))		//Get the Status Bit
			local_ack = 1;
		FC_CAL_Bit_Low_DDR(MX_I2C_SCL_PORT_X, MX_I2C_SCL_TRIS_X, MX_I2C_SCL_PIN_X);			//Set SCL Low
		return (local_ack);													//0 = Ack received : 1 = Ack not received
	#else
		R_IIC0_Type *iic = MX_I2C_REG_X;
		MX_UINT8 st = MX_I2C_STATE_X;

		//Transfer suspended by an earlier NACK / arbitration loss: caller must Stop
		if (iic->ICSR2 & (R_IIC0_ICSR2_NACKF_Msk | R_IIC0_ICSR2_AL_Msk))
			return 1;
		if (st & (RA_I2C_ST_RX | RA_I2C_ST_RESET | RA_I2C_ST_STOPREQ))
			return 1;														//Not possible in receive mode

		if (!RA_I2C_Wait(&iic->ICSR2, (uint8_t)R_IIC0_ICSR2_TDRE_Msk, 1))
			return 1;
		iic->ICDRT = Data;

		//Ninth clock: TEND (write) / RDRF (read address) / NACKF / AL
		if (!RA_I2C_Wait(&iic->ICSR2, (uint8_t)(R_IIC0_ICSR2_TEND_Msk | R_IIC0_ICSR2_RDRF_Msk |
												R_IIC0_ICSR2_NACKF_Msk | R_IIC0_ICSR2_AL_Msk), 1))
			return 1;
		if ((iic->ICSR2 & (R_IIC0_ICSR2_NACKF_Msk | R_IIC0_ICSR2_AL_Msk)) || iic->ICMR3_b.ACKBR)
			return 1;														//1 = Ack not received

		if ((st & RA_I2C_ST_ADDR) && (Data & 0x01))
		{
			//Read address acknowledged: RIIC switches to master receive and sets RDRF
			if (!RA_I2C_Wait(&iic->ICSR2, (uint8_t)R_IIC0_ICSR2_RDRF_Msk, 1))
				return 1;
			MX_I2C_STATE_X = RA_I2C_ST_RX | RA_I2C_ST_RXFIRST;
		}
		else
		{
			MX_I2C_STATE_X = 0;
		}
		return 0;															//0 = Ack received
	#endif
}

CALFUNCTION(MX_UINT8, FC_CAL_I2C_Master_RxByte_, (MX_UINT8 Last))
{
	#if (MX_I2C_CHANNEL_X == 0)												//Use Master I2C Software
		MX_UINT8 bit_mask;
		MX_UINT8 Data = 0;
		FC_CAL_Bit_In_DDR(MX_I2C_SDA_PORT_X, MX_I2C_SDA_TRIS_X, MX_I2C_SDA_PIN_X);			//Set SDA High
		MX_I2C_DELAY;
		for(bit_mask=0x80;bit_mask;bit_mask=bit_mask>>1)
		{
			FC_CAL_Bit_In_DDR(MX_I2C_SCL_PORT_X, MX_I2C_SCL_TRIS_X, MX_I2C_SCL_PIN_X);		//Set SCL High
			MX_I2C_DELAY;

			#if (MX_I2C_CLKSTRCH_X == 1)
				MX_I2C_TIMEOUT_X = 0xFFFF;
				while (FC_CAL_Bit_In(MX_I2C_SCL_PORT_X, MX_I2C_SCL_PIN_X) == 0 && MX_I2C_TIMEOUT_X--);		//Wait for the clock to go high - Clock stretching.
			#endif

			FC_CAL_Bit_In_DDR(MX_I2C_SDA_PORT_X, MX_I2C_SDA_TRIS_X, MX_I2C_SDA_PIN_X);
			if(FC_CAL_Bit_In(MX_I2C_SDA_PORT_X, MX_I2C_SDA_PIN_X))	//Read Incoming Bit
				Data = Data | bit_mask;														//Add data to variable
			FC_CAL_Bit_Low_DDR(MX_I2C_SCL_PORT_X, MX_I2C_SCL_TRIS_X, MX_I2C_SCL_PIN_X);		//Set SCL Low
			MX_I2C_DELAY;
		}
		if (Last)																		//Acknowledge?
		{
			FC_CAL_Bit_In_DDR(MX_I2C_SDA_PORT_X, MX_I2C_SDA_TRIS_X, MX_I2C_SDA_PIN_X);	//Send Nack
		}
		else
		{
			FC_CAL_Bit_Low_DDR(MX_I2C_SDA_PORT_X, MX_I2C_SDA_TRIS_X, MX_I2C_SDA_PIN_X);	//Send Ack
		}
		MX_I2C_DELAY;
		FC_CAL_Bit_In_DDR(MX_I2C_SCL_PORT_X, MX_I2C_SCL_TRIS_X, MX_I2C_SCL_PIN_X);		//Set SCL High
		MX_I2C_DELAY;
		FC_CAL_Bit_Low_DDR(MX_I2C_SCL_PORT_X, MX_I2C_SCL_TRIS_X, MX_I2C_SCL_PIN_X);		//Set SCL Low
		return (Data);
	#else
		R_IIC0_Type *iic = MX_I2C_REG_X;
		MX_UINT8 Data;

		if (!(MX_I2C_STATE_X & RA_I2C_ST_RX) || (MX_I2C_STATE_X & (RA_I2C_ST_STOPREQ | RA_I2C_ST_RESET)))
			return 0xFF;													//Not in master receive mode

		if (MX_I2C_STATE_X & RA_I2C_ST_RXFIRST)
		{
			//RDRFS = 1: RDRF at the 8th clock and SCL held low until ACKBT is written.
			//WAIT = 1: SCL held low after the 9th clock until ICDRR is read.
			iic->ICMR3_b.RDRFS = 1;
			iic->ICMR3_b.WAIT = 1;
			Data = iic->ICDRR;												//Dummy read starts the first byte
			(void)Data;
			MX_I2C_STATE_X &= (MX_UINT8)~RA_I2C_ST_RXFIRST;
		}

		if (!RA_I2C_Wait(&iic->ICSR2, (uint8_t)R_IIC0_ICSR2_RDRF_Msk, 1))
		{
			RA_I2C_HwSetup(iic, MX_I2C_BAUD_X);								//Device stopped responding
			MX_I2C_STATE_X = RA_I2C_ST_RESET;
			return 0xFF;
		}

		RA_I2C_SetAckBit(iic, Last);										//ACK / NACK for this byte, releases the 8th clock hold

		if (Last)
		{
			//Let the 9th (NACK) clock complete - SCL is then held low by WAIT - and
			//request the stop before the final read releases the bus (FSP rxi_read_data)
			delay_us(MX_I2C_HWBIT_US_X);
			iic->ICSR2 &= (uint8_t)~R_IIC0_ICSR2_STOP_Msk;
			iic->ICCR2 = (uint8_t)R_IIC0_ICCR2_SP_Msk;
			Data = iic->ICDRR;
			iic->ICMR3_b.WAIT = 0;
			MX_I2C_STATE_X |= RA_I2C_ST_STOPREQ;
		}
		else
		{
			Data = iic->ICDRR;												//Next byte starts after the ACK clock
		}
		return (Data);
	#endif
}




//Slave functions currently not implemented (as STARM)
CALFUNCTION(void, FC_CAL_I2C_Slave_Init_, (MX_UINT8 Address, MX_UINT8 Mask))
{

}

CALFUNCTION(void, FC_CAL_I2C_Slave_Uninit_, (void))
{

}

CALFUNCTION(MX_UINT8, FC_CAL_I2C_Slave_TxByte_, (MX_UINT8 Data))
{
	return (0);
}

CALFUNCTION(MX_UINT8, FC_CAL_I2C_Slave_RxByte_, (MX_UINT8 Last))
{
	return (0);
}

CALFUNCTION(MX_UINT8, FC_CAL_I2C_Slave_Status_, (void))
{
	return (0);
}



/**************************************************
	Master Transaction functions
**************************************************/

#define MX_I2C_ADDRESS_X		CAL_APPEND(MX_I2C_ADDRESS_, MX_I2C_NUM)
#define MX_I2C_INIT_X			CAL_APPEND(MX_I2C_INIT_, MX_I2C_NUM)

MX_UINT8 MX_I2C_ADDRESS_X;
MX_UINT8 MX_I2C_INIT_X = 0;


CALFUNCTION(MX_UINT8, FC_CAL_I2C_Transaction_Init_,   (MX_UINT8 SlaveAddress))
{
	MX_I2C_ADDRESS_X = SlaveAddress;

	if (MX_I2C_INIT_X == 0)
	{
		MX_I2C_INIT_X = 1;
		CALFUNCTION(, FC_CAL_I2C_Master_Init_, ());
	}
	return 1;	// Success
}

CALFUNCTION(MX_UINT16, FC_CAL_I2C_Transaction_Read_,   (MX_UINT8* Buffer, MX_UINT16 Size, MX_UINT16 Length))
{
	if (Length > Size) return 0;
	MX_UINT16 n = 0;

	CALFUNCTION( , FC_CAL_I2C_Master_Start_, ());
	if ( CALFUNCTION( , FC_CAL_I2C_Master_TxByte_, ((MX_I2C_ADDRESS_X<<1)|1)))
	{
		CALFUNCTION( , FC_CAL_I2C_Master_Stop_, ());
		return 0;
	}
	while (n < Length)
	{
		Buffer[n] = CALFUNCTION(, FC_CAL_I2C_Master_RxByte_, ((n+1==Length)?1:0));
		++n;
	}
	CALFUNCTION( , FC_CAL_I2C_Master_Stop_, ());
	return n;
}

CALFUNCTION(MX_UINT16, FC_CAL_I2C_Transaction_Write_,  (MX_UINT8* Buffer, MX_UINT16 Size, MX_UINT16 Length))
{
	MX_UINT8 sendStop = 1;
	if (Length & 0x8000)
	{
		Length = Length & 0x7FFF;
		sendStop = 0;
	}

	if (Length > Size) return 0;

	MX_UINT16 n = 0;
	CALFUNCTION( , FC_CAL_I2C_Master_Start_, ());
	if ( CALFUNCTION( , FC_CAL_I2C_Master_TxByte_, (MX_I2C_ADDRESS_X<<1)))
	{
		CALFUNCTION( , FC_CAL_I2C_Master_Stop_, ());
		return 0;
	}
	while (n < Length)
	{
		if ( CALFUNCTION( , FC_CAL_I2C_Master_TxByte_, (Buffer[n])))
		{
			sendStop = 1;			// NACK: always release the bus
			break;
		}
		++n;
	}
	if (sendStop)
		CALFUNCTION( , FC_CAL_I2C_Master_Stop_, ());
	return n;
}

CALFUNCTION(void,     FC_CAL_I2C_Transaction_Uninit_, (void))
{
	CALFUNCTION(, FC_CAL_I2C_Master_Uninit_, ());
	MX_I2C_INIT_X = 0;
}

