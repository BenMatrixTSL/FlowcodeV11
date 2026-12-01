// CRC: 3DA5483D3EF86CFE38B5E3C960DE4A4511D32E45531E8D014858B38D0BEA0EE44260FAD23F8F1C4BF7DD6EDF4DB3CABBE1AAA3F9717AFC52EAF54DB39CA65553D40765EF942CB299A9B11F738DF98E158417361DC682D376A0DEA07D95CB22D23959EC2F3EA56A103ED43B563E07D04FC8EAE5A45537CCE9D1C840902E0090AF2CC97A204224ECE27CDD55646F6EC7E33201A72DDDCA0DC306E29057D2805BFE52FEF7BDA8D89EC8549D34A0D5AD11F399FC09DE8996EB775F46DD81D99BFEC085BA243B5CDD521376AD1A7DB9B9D5F43F565616D7803A54
// REVISION: 3.0
// GUID: 16104065-CC4B-4445-98E2-623AFBE8CA05
// DATE: 01\12\2026
// DIR: CAL\RE\RE_CAL_SPI.c
/*********************************************************************
 *                  Flowcode CAL SPI File
 *
 * File: RE_CAL_SPI.c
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
 * 290316 | BR | Created
 * 220118 | LM | Add transaction functions
 * 301126 |    | Rewritten for Renesas RA on the FSP device header
 *
 */


/*
 * Renesas RA (RA4M1 / RA6Mx) SPI CAL
 *
 * Channel 0      : software (bit-banged) SPI on any GPIO, identical to STARM.
 * Channel 1..n   : hardware RSPI master, 8-bit, MSB first, polled, full duplex.
 *                  The RSPI instance comes from the chip definition <spi name='SPIn'>
 *                  token (MX_SPI_NAME_x = SPI0 -> R_SPI0, SPI1 -> R_SPI1).
 *                  The SSLn pins are NOT used: chip select is a GPIO driven by the
 *                  component.
 *
 * Register sequence follows the Renesas FSP r_spi driver (r_spi_hw_config,
 * r_spi_bit_width_config, R_SPI_Close, spi_eri_isr) and the register-level
 * ArduinoSPI::configSpi() / transfer() of ArduinoCore-renesas, which runs the same
 * RSPI on the Arduino Uno R4.
 *
 * Bit rate: RSPCK = PCLKA / (2 * (SPBR + 1) * 2^BRDV). The Flowcode prescaler
 * property is a divider of the CPU clock (Fosc/n); on RA PCLKA = ICLK, so the
 * divider is applied to PCLKA. Even dividers 2..512 are exact with BRDV = 0.
 *
 *   PR_SCALE | SPBR | BRDV | RSPCK @ PCLKA = 48 MHz
 *   ---------+------+------+-----------------------
 *       2    |   0  |   0  | 24 MHz    (RSPI maximum)
 *       4    |   1  |   0  | 12 MHz
 *       8    |   3  |   0  |  6 MHz
 *      16    |   7  |   0  |  3 MHz
 *      32    |  15  |   0  |  1.5 MHz
 *      64    |  31  |   0  |  750 kHz
 *     128    |  63  |   0  |  375 kHz
 *     256    | 127  |   0  |  187.5 kHz
 *
 * A PR_SCALE above 4096 is taken to be a bit rate in Hz (ESP/PICO style) and is
 * converted to the nearest rate that is not faster (FSP R_SPI_CalculateBitrate).
 *
 * SetPrescaler(n) follows the PIC32 CAL (n written straight to the baud register):
 * hardware RSPCK = PCLKA / (2 * (n + 1)); software channel half-bit delay = n us.
 */


//When using hardware SPI channels override port and pin conns with FCD conn definitions
//Only overwrite CS pin defines when using SPI in slave mode on a hardware channel
//Also sort out postscale and prescale options for hardware channels

#define MX_SPI_REF_X			CAL_APPEND(MX_SPI_REF, MX_SPI_NUM)
#define MX_SPI_CHANNEL_X		CAL_APPEND(MX_SPI_CHANNEL_, MX_SPI_NUM)
#define MX_SPI_MOSI_PIN_X		CAL_APPEND(MX_SPI_MOSI_PIN_, MX_SPI_NUM)
#define MX_SPI_MOSI_PORT_X		CAL_APPEND(MX_SPI_MOSI_PORT_, MX_SPI_NUM)
#define MX_SPI_MOSI_TRIS_X		CAL_APPEND(MX_SPI_MOSI_TRIS_, MX_SPI_NUM)
#define MX_SPI_MISO_PIN_X		CAL_APPEND(MX_SPI_MISO_PIN_, MX_SPI_NUM)
#define MX_SPI_MISO_PORT_X		CAL_APPEND(MX_SPI_MISO_PORT_, MX_SPI_NUM)
#define MX_SPI_MISO_TRIS_X		CAL_APPEND(MX_SPI_MISO_TRIS_, MX_SPI_NUM)
#define MX_SPI_SCK_PIN_X		CAL_APPEND(MX_SPI_SCK_PIN_, MX_SPI_NUM)
#define MX_SPI_SCK_PORT_X		CAL_APPEND(MX_SPI_SCK_PORT_, MX_SPI_NUM)
#define MX_SPI_SCK_TRIS_X		CAL_APPEND(MX_SPI_SCK_TRIS_, MX_SPI_NUM)
#define MX_SPI_CS_PIN_X			CAL_APPEND(MX_SPI_CS_PIN_, MX_SPI_NUM)
#define MX_SPI_CS_PORT_X		CAL_APPEND(MX_SPI_CS_PORT_, MX_SPI_NUM)
#define MX_SPI_CS_TRIS_X		CAL_APPEND(MX_SPI_CS_TRIS_, MX_SPI_NUM)
#define MX_SPI_BMODE_X			CAL_APPEND(MX_SPI_BMODE_, MX_SPI_NUM)
#define MX_SPI_PR_SCALE_X		CAL_APPEND(MX_SPI_PR_SCALE_, MX_SPI_NUM)
#define MX_SPI_PO_SCALE_X		CAL_APPEND(MX_SPI_PO_SCALE_, MX_SPI_NUM)
#define MX_SPI_INT_X			CAL_APPEND(MX_SPI_INT_, MX_SPI_NUM)

#define MX_SPI_X				CAL_APPEND(MX_SPI_NAME_, MX_SPI_NUM)		//SPI Name - eg SPI0
#define MX_SPI_REGS_X			CAL_APPEND(R_, MX_SPI_X)					//SPI registers - eg R_SPI0
#define MX_SPI_MSTP_X			CAL_APPEND(RA_SPI_MSTPB_, MX_SPI_X)			//MSTPCRB bit - eg RA_SPI_MSTPB_SPI0

#define MX_PRESCALE_VAR_X		CAL_APPEND(MX_PRESCALE_VAR_, MX_SPI_NUM)

#if (MX_SPI_PR_SCALE_X > 512)
	//Prescale property given as a bit rate in Hz: software half-bit delay in us (clamped to 1..255)
	MX_UINT8 MX_PRESCALE_VAR_X = ((500000UL / (MX_SPI_PR_SCALE_X)) > 255UL) ? 255U : (((500000UL / (MX_SPI_PR_SCALE_X)) < 1UL) ? 1U : (MX_UINT8)(500000UL / (MX_SPI_PR_SCALE_X)));
#else
	MX_UINT8 MX_PRESCALE_VAR_X = (MX_SPI_PR_SCALE_X / 2) - 1;
#endif


//Shared definitions (once for all SPI instances)
#ifndef RA_SPI_CAL_SHARED
#define RA_SPI_CAL_SHARED

	//Module stop bits in MSTPCRB: FSP bsp_module_stop.h BSP_MSTP_BIT_FSP_IP_SPI(ch) = 1 << (19 - ch)
	#define RA_SPI_MSTPB_SPI0		(19U)
	#define RA_SPI_MSTPB_SPI1		(18U)
	#define RA_SPI_MSTPB_SPI2		(17U)

	//Polling timeout (loop passes) - several ms at 48 MHz, longer than one byte at the slowest rate
	#define RA_SPI_TIMEOUT			(0x40000UL)

	#define RA_SPI_SPSR_ERRORS		(R_SPI0_SPSR_OVRF_Msk | R_SPI0_SPSR_MODF_Msk | R_SPI0_SPSR_PERF_Msk)

	//Convert a PCLKA divider (>= 2) to SPBR and BRDV. Same maths as FSP R_SPI_CalculateBitrate:
	//divider = 2 * (SPBR + 1) * 2^BRDV, smallest BRDV first, rounding towards the slower rate.
	static void RA_SPI_SetDivider(R_SPI0_Type *spi, uint32_t divider)
	{
		uint32_t brdv;
		uint32_t step;
		uint32_t spbr;

		if (divider < 2U)
			divider = 2U;
		if (divider > 4096U)
			divider = 4096U;

		for (brdv = 0U; brdv < 3U; brdv++)
		{
			if (divider <= (512UL << brdv))
				break;
		}

		step = 2UL << brdv;
		spbr = ((divider + step - 1U) / step) - 1U;

		spi->SPBR = (uint8_t)spbr;
		spi->SPCMD[0] = (uint16_t)((spi->SPCMD[0] & ~R_SPI0_SPCMD_BRDV_Msk) | (brdv << R_SPI0_SPCMD_BRDV_Pos));
	}

	//Clear error flags as FSP spi_eri_isr does: SPE = 0, read SPSR, write 0, SPE = 1
	static void RA_SPI_ClearErrors(R_SPI0_Type *spi)
	{
		spi->SPCR &= (uint8_t)~R_SPI0_SPCR_SPE_Msk;
		(void)spi->SPSR;
		spi->SPSR = 0U;
		spi->SPCR |= (uint8_t)R_SPI0_SPCR_SPE_Msk;
	}

#endif


//Function Prototypes
CALFUNCTION(MX_UINT8, FC_CAL_SPI_Master_Init_, (void));
CALFUNCTION(void, FC_CAL_SPI_Master_Uninit_, (void));
CALFUNCTION(MX_UINT8, FC_CAL_SPI_Master_Byte_, (MX_UINT8 DataOut));
CALFUNCTION(void, FC_CAL_SPI_SetPrescaler_, (MX_UINT8 Prescaler));

CALFUNCTION(void, FC_CAL_SPI_Slave_Init_, (void));
CALFUNCTION(void, FC_CAL_SPI_Slave_Uninit_, (void));
CALFUNCTION(void, FC_CAL_SPI_Slave_SetTxData_, (MX_UINT8 Data));
CALFUNCTION(MX_UINT8, FC_CAL_SPI_Slave_GetRxData_, (void));

CALFUNCTION(MX_UINT8, FC_CAL_SPI_Transaction_Init_,   (void));
CALFUNCTION(MX_UINT8, FC_CAL_SPI_Transaction_,   (MX_UINT8* Buffer, MX_UINT16 Size, MX_UINT16 Length));
CALFUNCTION(void,     FC_CAL_SPI_Transaction_Uninit_, (void));


//Bus Mode - Bit0=CKP=CPOL, Bit1=CKE=!CPHA, Bit2=CSMP
//CKP=CPOL - Clock Polarity - Idle State of the clock 0=0, 1=1
//CKE=CPHA - Clock Phase - Clock Edge 0=leading edge, 1=trailing edge
//CSMP - Input Data Bit Sample Phase

// There are 4 SPI clock modes as follows:
//
// SPI Mode | CKP (CPOL) | CKE (CPHA) | BMODE | Explanation
//----------+------------+--------------------+------------------------------------------------
//  1 (0,1) |  0   (0)   |  0   (1)   | xx00  | idle low;  data out on falling/trailing edge
//  3 (1,1) |  1   (1)   |  0   (1)   | xx01  | idle high; data out on rising/trailing edge
//  0 (0,0) |  0   (0)   |  1   (0)   | xx10  | idle low;  data out on rising/leading edge
//  2 (1,0) |  1   (1)   |  1   (0)   | xx11  | idle high; data out on falling/leading edge
//----------+------------+---------------------------------------------------------------------
//
// So:
//     BMODE & 0x01 = CKP =  CPOL
//     BMODE & 0x02 = CKE = !CPHA
//
// The hardware channel uses this table (as the software channel and the AVR/ESP CALs do):
// SPCMD0.CPOL = BMODE bit 0, SPCMD0.CPHA = NOT BMODE bit 1. The RSPI always samples in the
// middle of the bit, so BMODE bit 2 (sample at end) only affects the software channel.


#if (MX_SPI_CHANNEL_X > 0)

	#if (MX_SPI_BMODE_X & 0x01)
		#define MX_SPI_CPOL_BITS_X	(R_SPI0_SPCMD_CPOL_Msk)
	#else
		#define MX_SPI_CPOL_BITS_X	(0U)
	#endif

	#if ((MX_SPI_BMODE_X & 0x02) == 0)
		#define MX_SPI_CPHA_BITS_X	(R_SPI0_SPCMD_CPHA_Msk)
	#else
		#define MX_SPI_CPHA_BITS_X	(0U)
	#endif

	//PCLKA divider for the bit rate property (Fosc/n divider, or a rate in Hz if > 4096)
	#if (MX_SPI_PR_SCALE_X > 4096)
		#define MX_SPI_DIVIDER_X	((RA_PCLKA_HZ + (MX_SPI_PR_SCALE_X) - 1UL) / (MX_SPI_PR_SCALE_X))
	#else
		#define MX_SPI_DIVIDER_X	(MX_SPI_PR_SCALE_X)
	#endif

#endif


CALFUNCTION(MX_UINT8, FC_CAL_SPI_Master_Init_, (void))
{
	MX_UINT8 retVal = 1;

	#if (MX_SPI_CHANNEL_X == 0)
		FC_CAL_Bit_High_DDR (MX_SPI_MOSI_PORT_X, MX_SPI_MOSI_TRIS_X, MX_SPI_MOSI_PIN_X);		// MOSI pin is default high
		FC_CAL_Bit_In_DDR   (MX_SPI_MISO_PORT_X, MX_SPI_MISO_TRIS_X, MX_SPI_MISO_PIN_X);		// MISO pin is a input

		#if (MX_SPI_BMODE_X & 0x01)
			FC_CAL_Bit_High_DDR (MX_SPI_SCK_PORT_X, MX_SPI_SCK_TRIS_X, MX_SPI_SCK_PIN_X);		// Clock pin is default high
		#else
			FC_CAL_Bit_Low_DDR  (MX_SPI_SCK_PORT_X, MX_SPI_SCK_TRIS_X, MX_SPI_SCK_PIN_X);		// Clock pin is default low
		#endif
	#endif

	#if (MX_SPI_CHANNEL_X > 0)
		R_SPI0_Type *spi = MX_SPI_REGS_X;

		/* Power up the SPI module (FSP R_BSP_MODULE_START(FSP_IP_SPI, ch)) */
		RA_MSTP_START(MSTPCRB, MX_SPI_MSTP_X);

		/* Disable the unit while it is configured */
		spi->SPCR = 0U;

		/* Clear the status register - it must be read before it is cleared */
		(void)spi->SPSR;
		spi->SPSR = 0U;

		/* SPMS = 0 (SPI operation), TXMD = 0 (full duplex), MODFEN = 0, no interrupts, master.
		   The SSL pins are not routed, so no SSL signal reaches the bus (ArduinoSPI::configSpi). */
		spi->SPCR   = (uint8_t)R_SPI0_SPCR_MSTR_Msk;
		spi->SSLP   = 0U;
		spi->SPPCR  = (uint8_t)(R_SPI0_SPPCR_MOIFE_Msk | R_SPI0_SPPCR_MOIFV_Msk);	/* MOSI idles high, as the software channel */
		spi->SPCKD  = 0U;
		spi->SSLND  = 0U;
		spi->SPND   = 0U;
		spi->SPCR2  = (uint8_t)R_SPI0_SPCR2_SCKASE_Msk;		/* RSPCK auto-stop: no receive overrun in master mode */
		spi->SPSCR  = 0U;									/* Sequence length 1: SPCMD0 only */

		/* SPCMD0: CPOL/CPHA, SPB = 7 (8 bit), MSB first, SSLA = 0, no extra delays */
		spi->SPCMD[0] = (uint16_t)(MX_SPI_CPOL_BITS_X | MX_SPI_CPHA_BITS_X | (7UL << R_SPI0_SPCMD_SPB_Pos));
		RA_SPI_SetDivider(spi, MX_SPI_DIVIDER_X);			/* SPBR and SPCMD0.BRDV */

		spi->SPDCR2 = 0U;									/* No byte swap */
		spi->SPDCR  = (uint8_t)R_SPI0_SPDCR_SPBYT_Msk;		/* 1 frame, SPDR accessed as a byte (SPDR_BY) */

		/* Route the pins to the RSPI (PSEL depends only on the peripheral) */
		RA_PinPeripheral(RA_PORT_INDEX(MX_SPI_SCK_PORT_X),  MX_SPI_SCK_PIN_X,  RA_PSEL_SPI, RA_PFS_DSCR_MID);
		RA_PinPeripheral(RA_PORT_INDEX(MX_SPI_MOSI_PORT_X), MX_SPI_MOSI_PIN_X, RA_PSEL_SPI, RA_PFS_DSCR_MID);
		RA_PinPeripheral(RA_PORT_INDEX(MX_SPI_MISO_PORT_X), MX_SPI_MISO_PIN_X, RA_PSEL_SPI, RA_PFS_PCR);

		/* Enable the unit */
		spi->SPCR |= (uint8_t)R_SPI0_SPCR_SPE_Msk;
	#endif

	return (retVal);
}


CALFUNCTION(void, FC_CAL_SPI_Master_Uninit_, (void))
{
	#if (MX_SPI_CHANNEL_X > 0)
		R_SPI0_Type *spi = MX_SPI_REGS_X;

		/* As FSP R_SPI_Close: disable, then read and clear the status register */
		spi->SPCR &= (uint8_t)~R_SPI0_SPCR_SPE_Msk;
		(void)spi->SPSR;
		spi->SPSR = 0U;
	#endif

	//Reset Pins to Inputs (the RE IO functions also return the pins to GPIO mode)
	FC_CAL_Bit_In_DDR (MX_SPI_MOSI_PORT_X, MX_SPI_MOSI_TRIS_X, MX_SPI_MOSI_PIN_X);
	FC_CAL_Bit_In_DDR (MX_SPI_MISO_PORT_X, MX_SPI_MISO_TRIS_X, MX_SPI_MISO_PIN_X);
	FC_CAL_Bit_In_DDR (MX_SPI_SCK_PORT_X, MX_SPI_SCK_TRIS_X, MX_SPI_SCK_PIN_X);
}


CALFUNCTION(MX_UINT8, FC_CAL_SPI_Master_Byte_, (MX_UINT8 DataOut))
{
	MX_UINT8 retVal = 0;

	#if (MX_SPI_CHANNEL_X == 0)

		MX_UINT8 idx;
		for (idx = 0; idx < 8; idx++)
		{
			retVal = retVal << 1;

			//If mode 1 or 3, switch the clock
			#if ((MX_SPI_BMODE_X & 0x02) == 0x00)									//CKE = 0; (mode 1 or 3) Set SCK active before data
				#if ((MX_SPI_BMODE_X & 0x01) == 0x00)
					FC_CAL_Bit_High(MX_SPI_SCK_PORT_X, MX_SPI_SCK_PIN_X);			//CKP = 0; (mode 1)
				#else
					FC_CAL_Bit_Low(MX_SPI_SCK_PORT_X, MX_SPI_SCK_PIN_X);			//CKP = 1; (mode 3)
				#endif
			#endif

			//Data setup
			if (DataOut & 0x80)														//Test Data bit
				FC_CAL_Bit_High(MX_SPI_MOSI_PORT_X, MX_SPI_MOSI_PIN_X);				//Set SDO bit
			else
				FC_CAL_Bit_Low (MX_SPI_MOSI_PORT_X, MX_SPI_MOSI_PIN_X);				//Clear SDO bit

			//Clock delay
			FCI_DELAYBYTE_US(MX_PRESCALE_VAR_X);

			//Switch clock - high for modes 0 and 3; low for modes 1 and 2
			#if ((MX_SPI_BMODE_X & 0x02) == 0x02)									//CKE = 1; (mode 0 or 2)
				#if ((MX_SPI_BMODE_X & 0x01) == 0x00)
					FC_CAL_Bit_High(MX_SPI_SCK_PORT_X, MX_SPI_SCK_PIN_X);			//CKP = 0; (mode 0)
				#else
					FC_CAL_Bit_Low(MX_SPI_SCK_PORT_X, MX_SPI_SCK_PIN_X);			//CKP = 1; (mode 2)
				#endif
			#else
				#if ((MX_SPI_BMODE_X & 0x01) == 0x00)
					FC_CAL_Bit_Low(MX_SPI_SCK_PORT_X, MX_SPI_SCK_PIN_X);			//CKP = 0; (mode 1)
				#else
					FC_CAL_Bit_High(MX_SPI_SCK_PORT_X, MX_SPI_SCK_PIN_X);			//CKP = 1; (mode 3)
				#endif
			#endif

			//Sample at middle of data output?
			#if ((MX_SPI_BMODE_X & 0x04) == 0)										//Sample at the middle of period
				if(FC_CAL_Bit_In(MX_SPI_MISO_PORT_X, MX_SPI_MISO_PIN_X))
					retVal = retVal | 0x01;
				else
					retVal = retVal & 0xFE;
			#endif

			//Clock delay
			FCI_DELAYBYTE_US(MX_PRESCALE_VAR_X);

			//If mode 0 or 2, switch the clock
			#if ((MX_SPI_BMODE_X & 0x02) == 0x02)									//CKE = 1; (mode 0 or 2)
				#if ((MX_SPI_BMODE_X & 0x01) == 0x00)
					FC_CAL_Bit_Low(MX_SPI_SCK_PORT_X, MX_SPI_SCK_PIN_X);			//CKP = 0; (mode 0)
				#else
					FC_CAL_Bit_High(MX_SPI_SCK_PORT_X, MX_SPI_SCK_PIN_X);			//CKP = 1; (mode 2)
				#endif
			#endif

			//Sample at end of data output?
			#if ((MX_SPI_BMODE_X & 0x04) == 0x04)									//Sample at the end of period
				if(FC_CAL_Bit_In(MX_SPI_MISO_PORT_X, MX_SPI_MISO_PIN_X))
					retVal = retVal | 0x01;
				else
					retVal = retVal & 0xFE;
			#endif

			DataOut = DataOut << 1;							//Move to next data bit
		}
	#endif

	#if (MX_SPI_CHANNEL_X > 0)
		R_SPI0_Type *spi = MX_SPI_REGS_X;
		uint32_t timeout;

		/* Recover from a previous overrun / mode fault (FSP spi_eri_isr sequence) */
		if (spi->SPSR & RA_SPI_SPSR_ERRORS)
			RA_SPI_ClearErrors(spi);

		/* Discard a stale received byte */
		if (spi->SPSR & R_SPI0_SPSR_SPRF_Msk)
			(void)spi->SPDR_BY;

		/* Wait for room in the transmit buffer */
		timeout = RA_SPI_TIMEOUT;
		while (((spi->SPSR & R_SPI0_SPSR_SPTEF_Msk) == 0U) && --timeout);
		if (timeout == 0U)
			return (retVal);

		/* Full-duplex byte: write, wait for receive buffer full, read (byte access as FSP / Arduino) */
		spi->SPDR_BY = DataOut;

		timeout = RA_SPI_TIMEOUT;
		while (((spi->SPSR & R_SPI0_SPSR_SPRF_Msk) == 0U) && --timeout);
		if (timeout == 0U)
			return (retVal);

		retVal = spi->SPDR_BY;
	#endif

	return (retVal);
}


CALFUNCTION(void, FC_CAL_SPI_SetPrescaler_, (MX_UINT8 Prescaler))
{
	MX_PRESCALE_VAR_X = Prescaler;

	#if (MX_SPI_CHANNEL_X > 0)
		//Prescaler is the SPBR value: RSPCK = PCLKA / (2 * (Prescaler + 1)), BRDV = 0
		R_SPI0_Type *spi = MX_SPI_REGS_X;
		uint8_t enabled = (uint8_t)(spi->SPCR & R_SPI0_SPCR_SPE_Msk);

		spi->SPCR &= (uint8_t)~R_SPI0_SPCR_SPE_Msk;
		RA_SPI_SetDivider(spi, 2UL * ((uint32_t)Prescaler + 1UL));
		spi->SPCR |= enabled;
	#endif
}




//Not currently implemented

CALFUNCTION(void, FC_CAL_SPI_Slave_Init_, (void))
{

}

CALFUNCTION(void, FC_CAL_SPI_Slave_Uninit_, (void))
{

}

CALFUNCTION(void, FC_CAL_SPI_Slave_SetTxData_, (MX_UINT8 Data))
{

}

CALFUNCTION(MX_UINT8, FC_CAL_SPI_Slave_GetRxData_, (void))
{
	return(0);
}



/**************************************************
	SPI Master Transaction based functions
**************************************************/

CALFUNCTION(MX_UINT8, FC_CAL_SPI_Transaction_Init_,   (void))
{
	CALFUNCTION(, FC_CAL_SPI_Master_Init_, ());
	return 1;	// Success
}

CALFUNCTION(MX_UINT8, FC_CAL_SPI_Transaction_,   (MX_UINT8* Buffer, MX_UINT16 Size, MX_UINT16 Length))
{
	if (Length > Size) return 0;
	MX_UINT16 n = 0;
	while (n < Length)
	{
		Buffer[n] = CALFUNCTION(, FC_CAL_SPI_Master_Byte_, (Buffer[n]));
		++n;
	}
	return 1;		// Success
}

CALFUNCTION(void, FC_CAL_SPI_Transaction_Uninit_, (void))
{
	CALFUNCTION(, FC_CAL_SPI_Master_Uninit_, ());
}


#undef MX_SPI_PR_SCALE_X
#undef MX_SPI_CPOL_BITS_X
#undef MX_SPI_CPHA_BITS_X
#undef MX_SPI_DIVIDER_X

