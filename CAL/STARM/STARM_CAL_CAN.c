// CRC: 675B15CA0DE03A7497A65F03351863B93D8DFBB3B6960DACF67DB601F837E3BE7E28FE73F0197C0C4D63430680B7A772186EF292F6E67B0826724E02FB1A5213959E45E6CA30B9E43CF693D0E7996D2F40F95D75065804C8A9B11F738DF98E15552BA204AD13F49E88C913ED3099C41C01B3F0FC65D3C7B8687534771809B733E427FCB6472B2D1365BF8F928E7003834383D1C6578F97D6FBDB03A1A26E5134F14BA9355CCDD5A247BF5C49B72983E6B254306AC2F96ADB549D34A0D5AD11F32420D5B93B1CB38C12F90F1E15FB9BF34DF06212FE4207999A9734F14306F80A27D6A9F323037F27
// REVISION: 4.0
// GUID: 53DEE894-165D-48B3-B7AB-DDD3ADA35E8D
// DATE: 08\12\2026
// DIR: CAL\STARM\STARM_CAL_CAN.c
/*********************************************************************
 *                  Flowcode CAL CAN File
 *
 * File: STARM_CAL_CAN.c
 *
 * (c) 2011-2019 Matrix TSL
 * http://www.matrixtsl.com
 *
 * Software License Agreement
 *
 * The software supplied herewith by Matrix TSL (the
 * Company) for its Flowcode graphical programming language is
 * intended and supplied to you, the Companys customer, for use
 * solely and exclusively on the Company's products. The software
 * is owned by the Company, and is protected under applicable
 * copyright laws. All rights are reserved. Any use in violation
 * of the foregoing restrictions may subject the user to criminal
 * sanctions under applicable laws, as well as to civil liability
 * for the breach of the terms and conditions of this licence.
 *
 * THIS SOFTWARE IS PROVIDED IN AN AS IS CONDITION. NO WARRANTIES,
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
 * 280519 | LM | Created
 * 071226 | -- | STM32H7 FDCAN support (classic frames), filter banks 2-5 now use mask 1
 *
 */

#ifndef STARM_CAL_CAN_DEF
	#define STARM_CAL_CAN_DEF
	#define MX_CAN_REJECT_ALL 	(0)
	#define MX_CAN_USE_FILTERS	(1)
	#define MX_CAN_ACCEPT_ALL 	(2)
	#if defined(STM32H7) && defined(FDCAN1)
		#define MX_CAN_FDCAN				// H7: FDCAN peripheral in classic CAN mode
	#endif
#endif

//Function Prototypes
CALFUNCTION(void, FC_CAL_Internal_CAN_Init_, (void));
CALFUNCTION(void, FC_CAL_Internal_CAN_Uninit_, (void));
CALFUNCTION(void, FC_CAL_Internal_CAN_SendBuffer_, (MX_UINT8 buffer));
CALFUNCTION(MX_UINT8, FC_CAL_Internal_CAN_CheckRx_, (MX_UINT8 buffer));
CALFUNCTION(void, FC_CAL_Internal_CAN_SetTxData_, (MX_UINT8 buffer, MX_UINT8 data_cnt, MX_UINT8 d0, MX_UINT8 d1, MX_UINT8 d2, MX_UINT8 d3, MX_UINT8 d4, MX_UINT8 d5, MX_UINT8 d6, MX_UINT8 d7));
CALFUNCTION(void, FC_CAL_Internal_CAN_SetTxIdentStd_, (MX_UINT8 buffer, MX_UINT8 hi, MX_UINT8 lo));
CALFUNCTION(void, FC_CAL_Internal_CAN_SetTxIdentExd_, (MX_UINT8 buffer, MX_UINT8 id3, MX_UINT8 id2, MX_UINT8 id1, MX_UINT8 id0));
CALFUNCTION(void, FC_CAL_Internal_CAN_SetRxFilterStd_, (MX_UINT8 filter, MX_UINT8 hi, MX_UINT8 lo));
CALFUNCTION(void, FC_CAL_Internal_CAN_SetRxFilterExd_, (MX_UINT8 filter, MX_UINT8 id3, MX_UINT8 id2, MX_UINT8 id1, MX_UINT8 id0));
CALFUNCTION(void, FC_CAL_Internal_CAN_SetRxMaskStd_, (MX_UINT8 filter, MX_UINT8 hi, MX_UINT8 lo));
CALFUNCTION(void, FC_CAL_Internal_CAN_SetRxMaskExd_, (MX_UINT8 filter, MX_UINT8 id3, MX_UINT8 id2, MX_UINT8 id1, MX_UINT8 id0));

CALFUNCTION(void, FC_CAL_Internal_CAN_SetRxMask_, (MX_UINT8 mask, MX_UINT32 id));
CALFUNCTION(void, FC_CAL_Internal_CAN_SetRxFilter_, (MX_UINT8 filter, MX_UINT32 id));
CALFUNCTION(void, FC_CAL_Internal_CAN_SetTxIdent_, (MX_UINT8 buffer, MX_UINT32 id));
CALFUNCTION(MX_UINT32, FC_CAL_Internal_CAN_GetRxIdent_, (MX_UINT8 buffer));
CALFUNCTION(MX_UINT8, FC_CAL_Internal_CAN_GetRxDataCount_, (MX_UINT8 buffer));
CALFUNCTION(MX_UINT8, FC_CAL_Internal_CAN_GetRxData_, (MX_UINT8 buffer, MX_UINT8 index));

CALFUNCTION(void, FC_CAL_Internal_CAN_SetRxBank_, (MX_UINT8 bank));


#define MX_CAN_CHANNEL_X		CAL_APPEND(MX_CAN_CHANNEL_, MX_CAN_NUM)
#define MX_CAN_CFG_X			CAL_APPEND(MX_CAN_CFG_, MX_CAN_NUM)
#define MX_CAN_EXID_X			CAL_APPEND(MX_CAN_EXID_, MX_CAN_NUM)

#define MX_CAN_RXB0CFG_X		CAL_APPEND(MX_CAN_RXB0CFG_, MX_CAN_NUM)
#define MX_CAN_RXB1CFG_X		CAL_APPEND(MX_CAN_RXB1CFG_, MX_CAN_NUM)

#define MX_CAN_RXM0_X			(MX_UINT32)CAL_APPEND(MX_CAN_RXM0_, MX_CAN_NUM)
#define MX_CAN_RXM1_X			(MX_UINT32)CAL_APPEND(MX_CAN_RXM1_, MX_CAN_NUM)

#define MX_CAN_RXF0_X			(MX_UINT32)CAL_APPEND(MX_CAN_RXF0_, MX_CAN_NUM)
#define MX_CAN_RXF1_X			(MX_UINT32)CAL_APPEND(MX_CAN_RXF1_, MX_CAN_NUM)
#define MX_CAN_RXF2_X			(MX_UINT32)CAL_APPEND(MX_CAN_RXF2_, MX_CAN_NUM)
#define MX_CAN_RXF3_X			(MX_UINT32)CAL_APPEND(MX_CAN_RXF3_, MX_CAN_NUM)
#define MX_CAN_RXF4_X			(MX_UINT32)CAL_APPEND(MX_CAN_RXF4_, MX_CAN_NUM)
#define MX_CAN_RXF5_X			(MX_UINT32)CAL_APPEND(MX_CAN_RXF5_, MX_CAN_NUM)

#define MX_CAN_TXB0ID_X			(MX_UINT32)CAL_APPEND(MX_CAN_TXB0ID_, MX_CAN_NUM)
#define MX_CAN_TXB0LEN_X		CAL_APPEND(MX_CAN_TXB0LEN_, MX_CAN_NUM)
#define MX_CAN_TXB0DB0_X		CAL_APPEND(MX_CAN_TXB0DB0_, MX_CAN_NUM)
#define MX_CAN_TXB0DB1_X		CAL_APPEND(MX_CAN_TXB0DB1_, MX_CAN_NUM)
#define MX_CAN_TXB0DB2_X		CAL_APPEND(MX_CAN_TXB0DB2_, MX_CAN_NUM)
#define MX_CAN_TXB0DB3_X		CAL_APPEND(MX_CAN_TXB0DB3_, MX_CAN_NUM)
#define MX_CAN_TXB0DB4_X		CAL_APPEND(MX_CAN_TXB0DB4_, MX_CAN_NUM)
#define MX_CAN_TXB0DB5_X		CAL_APPEND(MX_CAN_TXB0DB5_, MX_CAN_NUM)
#define MX_CAN_TXB0DB6_X		CAL_APPEND(MX_CAN_TXB0DB6_, MX_CAN_NUM)
#define MX_CAN_TXB0DB7_X		CAL_APPEND(MX_CAN_TXB0DB7_, MX_CAN_NUM)

#define MX_CAN_TXB1ID_X			(MX_UINT32)CAL_APPEND(MX_CAN_TXB1ID_, MX_CAN_NUM)
#define MX_CAN_TXB1LEN_X		CAL_APPEND(MX_CAN_TXB1LEN_, MX_CAN_NUM)
#define MX_CAN_TXB1DB0_X		CAL_APPEND(MX_CAN_TXB1DB0_, MX_CAN_NUM)
#define MX_CAN_TXB1DB1_X		CAL_APPEND(MX_CAN_TXB1DB1_, MX_CAN_NUM)
#define MX_CAN_TXB1DB2_X		CAL_APPEND(MX_CAN_TXB1DB2_, MX_CAN_NUM)
#define MX_CAN_TXB1DB3_X		CAL_APPEND(MX_CAN_TXB1DB3_, MX_CAN_NUM)
#define MX_CAN_TXB1DB4_X		CAL_APPEND(MX_CAN_TXB1DB4_, MX_CAN_NUM)
#define MX_CAN_TXB1DB5_X		CAL_APPEND(MX_CAN_TXB1DB5_, MX_CAN_NUM)
#define MX_CAN_TXB1DB6_X		CAL_APPEND(MX_CAN_TXB1DB6_, MX_CAN_NUM)
#define MX_CAN_TXB1DB7_X		CAL_APPEND(MX_CAN_TXB1DB7_, MX_CAN_NUM)

#define MX_CAN_TXB2ID_X			(MX_UINT32)CAL_APPEND(MX_CAN_TXB2ID_, MX_CAN_NUM)
#define MX_CAN_TXB2LEN_X		CAL_APPEND(MX_CAN_TXB2LEN_, MX_CAN_NUM)
#define MX_CAN_TXB2DB0_X		CAL_APPEND(MX_CAN_TXB2DB0_, MX_CAN_NUM)
#define MX_CAN_TXB2DB1_X		CAL_APPEND(MX_CAN_TXB2DB1_, MX_CAN_NUM)
#define MX_CAN_TXB2DB2_X		CAL_APPEND(MX_CAN_TXB2DB2_, MX_CAN_NUM)
#define MX_CAN_TXB2DB3_X		CAL_APPEND(MX_CAN_TXB2DB3_, MX_CAN_NUM)
#define MX_CAN_TXB2DB4_X		CAL_APPEND(MX_CAN_TXB2DB4_, MX_CAN_NUM)
#define MX_CAN_TXB2DB5_X		CAL_APPEND(MX_CAN_TXB2DB5_, MX_CAN_NUM)
#define MX_CAN_TXB2DB6_X		CAL_APPEND(MX_CAN_TXB2DB6_, MX_CAN_NUM)
#define MX_CAN_TXB2DB7_X		CAL_APPEND(MX_CAN_TXB2DB7_, MX_CAN_NUM)

#define MX_CAN_TX_DLC_X			CAL_APPEND(MX_CAN_TX_DLC_, MX_CAN_NUM)
#define MX_CAN_TX_DATA_X		CAL_APPEND(MX_CAN_TX_DATA_, MX_CAN_NUM)
#define MX_CAN_TX_ID_X			CAL_APPEND(MX_CAN_TX_ID_, MX_CAN_NUM)
#define MX_CAN_TX_EXID_X			CAL_APPEND(MX_CAN_TX_EXID_, MX_CAN_NUM)

#define MX_CAN_RX_DLC_X			CAL_APPEND(MX_CAN_RX_DLC_, MX_CAN_NUM)
#define MX_CAN_RX_DATA_X		CAL_APPEND(MX_CAN_RX_DATA_, MX_CAN_NUM)
#define MX_CAN_RX_ID_X			CAL_APPEND(MX_CAN_RX_ID_, MX_CAN_NUM)
#define MX_CAN_RX_EXID_X		CAL_APPEND(MX_CAN_RX_EXID_, MX_CAN_NUM)

#define MX_CAN_RX_MASK_X		CAL_APPEND(MX_CAN_RX_MASK_, MX_CAN_NUM)
#define MX_CAN_RX_FILTER_X		CAL_APPEND(MX_CAN_RX_FILTER_, MX_CAN_NUM)

#define MX_CAN_BUFFER_X		CAL_APPEND(MX_CAN_BUFFER_, MX_CAN_NUM)
#define MX_CAN_HANDLE_X		CAL_APPEND(MX_CAN_HANDLE_, MX_CAN_NUM)

// Some new defines that we need from the CAN component properties
#define MX_CAN_BUS_RATE_X		CAL_APPEND(MX_CAN_BUS_RATE_, MX_CAN_NUM)
#define MX_CAN_SJW_X			CAL_APPEND(MX_CAN_SJW_, MX_CAN_NUM)
#define MX_CAN_SAMPLE_X			CAL_APPEND(MX_CAN_SAMPLE_, MX_CAN_NUM)

// Port Pin and Alt settings
#define MX_CAN_RX_PIN_X		CAL_APPEND(MX_CAN_RX_PIN_, MX_CAN_NUM)
#define MX_CAN_RX_PORT_X	CAL_APPEND(MX_CAN_RX_PORT_, MX_CAN_NUM)
#define MX_CAN_RX_AF_X		CAL_APPEND(MX_CAN_RX_AF_, MX_CAN_NUM)
#define MX_CAN_TX_PIN_X		CAL_APPEND(MX_CAN_TX_PIN_, MX_CAN_NUM)
#define MX_CAN_TX_PORT_X	CAL_APPEND(MX_CAN_TX_PORT_, MX_CAN_NUM)
#define MX_CAN_TX_AF_X		CAL_APPEND(MX_CAN_TX_AF_, MX_CAN_NUM)

// Just for test
#ifndef MX_CAN_RX_PIN_1
	#warning "MX_CAN_RX_PIN_1 not defined, using test value"
	#define MX_CAN_RX_PIN_1 11
#endif
#ifndef MX_CAN_TX_PIN_1
	#warning "MX_CAN_TX_PIN_1 not defined, using test value"
	#define MX_CAN_TX_PIN_1 12
#endif
#ifndef MX_CAN_RX_PORT_1
	#warning "MX_CAN_RX_PORT_1 not defined, using test value"
	#define MX_CAN_RX_PORT_1 GPIOA
#endif
#ifndef MX_CAN_TX_PORT_1
	#warning "MX_CAN_TX_PORT_1 not defined, using test value"
	#define MX_CAN_TX_PORT_1 GPIOA
#endif
#ifndef MX_CAN_RX_AF_1
	#warning "MX_CAN_RX_AF_1 not defined, using test value"
	#define MX_CAN_RX_AF_1 9
#endif
#ifndef MX_CAN_TX_AF_1
	#warning "MX_CAN_TX_AF_1 not defined, using test value"
	#define MX_CAN_TX_AF_1 9
#endif



// Received data buffers, two, for Flowcode API
MX_UINT8  MX_CAN_RX_DLC_X[2];
MX_UINT8  MX_CAN_RX_DATA_X[2][8];
MX_UINT32 MX_CAN_RX_ID_X[2];
MX_UINT32 MX_CAN_RX_EXID_X[2];
// Mask and Filter control
MX_UINT8  MX_CAN_RX_ACTIVE_BANKS_X;
MX_UINT32 MX_CAN_RX_MASK_X[2];
MX_UINT32 MX_CAN_RX_FILTER_X[6];

// Transmit data buffers, three, for Flowcode API
MX_UINT8  MX_CAN_TX_DLC_X[3];
MX_UINT8  MX_CAN_TX_DATA_X[3][8];
MX_UINT32 MX_CAN_TX_ID_X[3];
MX_UINT32 MX_CAN_TX_EXID_X[3];

#ifdef MX_CAN_FDCAN
/*******************************************************************************************
* STM32H7 FDCAN, classic CAN frames only. Channel 1 = FDCAN1, channel 2 = FDCAN2.
* Kernel clock is HSE (switched on if needed), else PLL1Q; the bit timing is worked out
* from the real kernel clock. Each channel has its own 1280 words of message RAM:
* 6 standard + 6 extended filters, two 8 element receive FIFOs and a 3 element transmit FIFO.
* Filter banks 0,1 feed receive FIFO 0 (Flowcode buffer 0) and banks 2-5 feed FIFO 1, each
* bank is a classic mask filter set for both standard and extended IDs.
* Frames that match no filter are rejected, as are remote frames.
* #define MX_CAN_TEST_LOOPBACK for internal loopback (no transceiver needed).
*******************************************************************************************/

// Create CAN Instance
FDCAN_HandleTypeDef MX_CAN_HANDLE_X;

CALFUNCTION(void, FC_CAL_Internal_CAN_Init_, (void))
{
	#if (MX_CAN_CHANNEL_X == 1)||(MX_CAN_CHANNEL_X == 2)
		GPIO_InitTypeDef GPIO_InitStruct = {0};
		RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};
		MX_UINT32 clk, rate, brp, tq, seg2, sjw, sp, i;

		// Setup the port pin mappings
		GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
		GPIO_InitStruct.Pull      = GPIO_NOPULL;
		GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_HIGH;
		GPIO_InitStruct.Pin       = 1 << MX_CAN_TX_PIN_X;
		GPIO_InitStruct.Alternate = MX_CAN_TX_AF_X;
		HAL_GPIO_Init(MX_CAN_TX_PORT_X, &GPIO_InitStruct);

		GPIO_InitStruct.Pull      = GPIO_PULLUP;		// recessive if no transceiver is fitted
		GPIO_InitStruct.Pin       = 1 << MX_CAN_RX_PIN_X;
		GPIO_InitStruct.Alternate = MX_CAN_RX_AF_X;
		HAL_GPIO_Init(MX_CAN_RX_PORT_X, &GPIO_InitStruct);

		// Setup defaults
		MX_CAN_RX_ACTIVE_BANKS_X = 0;
		MX_CAN_TX_EXID_X[0] = MX_CAN_EXID_X;
		MX_CAN_TX_EXID_X[1] = MX_CAN_EXID_X;
		MX_CAN_TX_EXID_X[2] = MX_CAN_EXID_X;

		// Kernel clock: HSE, else PLL1Q
		if ((RCC->CR & RCC_CR_HSERDY) == 0)
		{
			RCC->CR |= RCC_CR_HSEON;
			for (i = 0; (i < 2000000) && ((RCC->CR & RCC_CR_HSERDY) == 0); i++);
		}
		PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_FDCAN;
		if (RCC->CR & RCC_CR_HSERDY)
		{
			PeriphClkInit.FdcanClockSelection = RCC_FDCANCLKSOURCE_HSE;
		}
		else
		{
			__HAL_RCC_PLLCLKOUT_ENABLE(RCC_PLL1_DIVQ);
			PeriphClkInit.FdcanClockSelection = RCC_FDCANCLKSOURCE_PLL;
		}
		HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit);
		__HAL_RCC_FDCAN_CLK_ENABLE();
		clk = HAL_RCCEx_GetPeriphCLKFreq(RCC_PERIPHCLK_FDCAN);

		#if   (MX_CAN_BUS_RATE_X == 3)
			rate = 1000000;
		#elif (MX_CAN_BUS_RATE_X == 2)
			rate = 500000;
		#elif (MX_CAN_BUS_RATE_X == 1)
			rate = 250000;
		#else
			rate = 125000;
		#endif

		// Most time quanta (25 down to 8) that give the bit rate exactly
		for (tq = 25; tq >= 8; tq--)
			if ((clk % (rate * tq)) == 0)
				break;
		if (tq < 8)
			tq = 10;
		brp = clk / (rate * tq);
		if (brp < 1)
			brp = 1;
		if (brp > 512)
			brp = 512;

		// Sample point 50/60/70/80%
		#if (MX_CAN_SAMPLE_X >= 0) && (MX_CAN_SAMPLE_X <= 3)
			sp = 50 + (10 * MX_CAN_SAMPLE_X);
		#else
			sp = 50;
		#endif
		seg2 = ((tq * (100 - sp)) + 50) / 100;
		if (seg2 < 2)
			seg2 = 2;

		#if (MX_CAN_SJW_X >= 0) && (MX_CAN_SJW_X <= 3)
			sjw = MX_CAN_SJW_X + 1;
		#else
			sjw = 2;
		#endif
		if (sjw > seg2)
			sjw = seg2;

		#if (MX_CAN_CHANNEL_X == 2)
			MX_CAN_HANDLE_X.Instance = FDCAN2;
			MX_CAN_HANDLE_X.Init.MessageRAMOffset = 1280;
		#else
			MX_CAN_HANDLE_X.Instance = FDCAN1;
			MX_CAN_HANDLE_X.Init.MessageRAMOffset = 0;
		#endif
		MX_CAN_HANDLE_X.Init.FrameFormat = FDCAN_FRAME_CLASSIC;
		#ifdef MX_CAN_TEST_LOOPBACK
			MX_CAN_HANDLE_X.Init.Mode = FDCAN_MODE_INTERNAL_LOOPBACK;
		#else
			MX_CAN_HANDLE_X.Init.Mode = FDCAN_MODE_NORMAL;
		#endif
		MX_CAN_HANDLE_X.Init.AutoRetransmission = DISABLE;
		MX_CAN_HANDLE_X.Init.TransmitPause = DISABLE;
		MX_CAN_HANDLE_X.Init.ProtocolException = DISABLE;
		MX_CAN_HANDLE_X.Init.NominalPrescaler = brp;
		MX_CAN_HANDLE_X.Init.NominalSyncJumpWidth = sjw;
		MX_CAN_HANDLE_X.Init.NominalTimeSeg1 = tq - 1 - seg2;
		MX_CAN_HANDLE_X.Init.NominalTimeSeg2 = seg2;
		MX_CAN_HANDLE_X.Init.DataPrescaler = 1;
		MX_CAN_HANDLE_X.Init.DataSyncJumpWidth = 1;
		MX_CAN_HANDLE_X.Init.DataTimeSeg1 = 1;
		MX_CAN_HANDLE_X.Init.DataTimeSeg2 = 1;
		MX_CAN_HANDLE_X.Init.StdFiltersNbr = 6;
		MX_CAN_HANDLE_X.Init.ExtFiltersNbr = 6;
		MX_CAN_HANDLE_X.Init.RxFifo0ElmtsNbr = 8;
		MX_CAN_HANDLE_X.Init.RxFifo0ElmtSize = FDCAN_DATA_BYTES_8;
		MX_CAN_HANDLE_X.Init.RxFifo1ElmtsNbr = 8;
		MX_CAN_HANDLE_X.Init.RxFifo1ElmtSize = FDCAN_DATA_BYTES_8;
		MX_CAN_HANDLE_X.Init.RxBuffersNbr = 0;
		MX_CAN_HANDLE_X.Init.RxBufferSize = FDCAN_DATA_BYTES_8;
		MX_CAN_HANDLE_X.Init.TxEventsNbr = 0;
		MX_CAN_HANDLE_X.Init.TxBuffersNbr = 0;
		MX_CAN_HANDLE_X.Init.TxFifoQueueElmtsNbr = 3;
		MX_CAN_HANDLE_X.Init.TxFifoQueueMode = FDCAN_TX_FIFO_OPERATION;
		MX_CAN_HANDLE_X.Init.TxElmtSize = FDCAN_DATA_BYTES_8;
		HAL_FDCAN_Init(&MX_CAN_HANDLE_X);
		HAL_FDCAN_ConfigGlobalFilter(&MX_CAN_HANDLE_X, FDCAN_REJECT, FDCAN_REJECT, FDCAN_REJECT_REMOTE, FDCAN_REJECT_REMOTE);

		// Preload the transmit buffers with the property set values
		CALFUNCTION( , FC_CAL_Internal_CAN_SetTxIdent_, (0, MX_CAN_TXB0ID_X));
		CALFUNCTION( , FC_CAL_Internal_CAN_SetTxData_, (0, MX_CAN_TXB0LEN_X, MX_CAN_TXB0DB0_X, MX_CAN_TXB0DB1_X, MX_CAN_TXB0DB2_X, MX_CAN_TXB0DB3_X, MX_CAN_TXB0DB4_X, MX_CAN_TXB0DB5_X, MX_CAN_TXB0DB6_X, MX_CAN_TXB0DB7_X));
		CALFUNCTION( , FC_CAL_Internal_CAN_SetTxIdent_, (1, MX_CAN_TXB1ID_X));
		CALFUNCTION( , FC_CAL_Internal_CAN_SetTxData_, (1, MX_CAN_TXB1LEN_X, MX_CAN_TXB1DB0_X, MX_CAN_TXB1DB1_X, MX_CAN_TXB1DB2_X, MX_CAN_TXB1DB3_X, MX_CAN_TXB1DB4_X, MX_CAN_TXB1DB5_X, MX_CAN_TXB1DB6_X, MX_CAN_TXB1DB7_X));
		CALFUNCTION( , FC_CAL_Internal_CAN_SetTxIdent_, (2, MX_CAN_TXB2ID_X));
		CALFUNCTION( , FC_CAL_Internal_CAN_SetTxData_, (2, MX_CAN_TXB2LEN_X, MX_CAN_TXB2DB0_X, MX_CAN_TXB2DB1_X, MX_CAN_TXB2DB2_X, MX_CAN_TXB2DB3_X, MX_CAN_TXB2DB4_X, MX_CAN_TXB2DB5_X, MX_CAN_TXB2DB6_X, MX_CAN_TXB2DB7_X));

		// Receive buffer 0 accept configs (Mask, Filter etc)
		#if (MX_CAN_RXB0CFG_X == MX_CAN_REJECT_ALL)
			CALFUNCTION( , FC_CAL_Internal_CAN_SetRxMask_, (0, -1));
			CALFUNCTION( , FC_CAL_Internal_CAN_SetRxFilter_, (0, 0));
		#elif (MX_CAN_RXB0CFG_X == MX_CAN_USE_FILTERS)
			CALFUNCTION( , FC_CAL_Internal_CAN_SetRxMask_, (0, MX_CAN_RXM0_X));
			CALFUNCTION( , FC_CAL_Internal_CAN_SetRxFilter_, (0, MX_CAN_RXF0_X));
			CALFUNCTION( , FC_CAL_Internal_CAN_SetRxFilter_, (1, MX_CAN_RXF1_X));
		#else
			CALFUNCTION( , FC_CAL_Internal_CAN_SetRxMask_, (0, 0));
			CALFUNCTION( , FC_CAL_Internal_CAN_SetRxFilter_, (0, 0));
		#endif

		// Receive buffer 1 accept configs (Mask, Filter etc)
		#if (MX_CAN_RXB1CFG_X == MX_CAN_REJECT_ALL)
			CALFUNCTION( , FC_CAL_Internal_CAN_SetRxMask_, (1, -1));
			CALFUNCTION( , FC_CAL_Internal_CAN_SetRxFilter_, (2, 0));
		#elif (MX_CAN_RXB1CFG_X == MX_CAN_USE_FILTERS)
			CALFUNCTION( , FC_CAL_Internal_CAN_SetRxMask_, (1, MX_CAN_RXM1_X));
			CALFUNCTION( , FC_CAL_Internal_CAN_SetRxFilter_, (2, MX_CAN_RXF2_X));
			CALFUNCTION( , FC_CAL_Internal_CAN_SetRxFilter_, (3, MX_CAN_RXF3_X));
			CALFUNCTION( , FC_CAL_Internal_CAN_SetRxFilter_, (4, MX_CAN_RXF4_X));
			CALFUNCTION( , FC_CAL_Internal_CAN_SetRxFilter_, (5, MX_CAN_RXF5_X));
		#else
			CALFUNCTION( , FC_CAL_Internal_CAN_SetRxMask_, (1, 0));
			CALFUNCTION( , FC_CAL_Internal_CAN_SetRxFilter_, (2, 0));
		#endif

		HAL_FDCAN_Start(&MX_CAN_HANDLE_X);
	#endif
}

#else	// bxCAN

// Create CAN Instance
CAN_HandleTypeDef MX_CAN_HANDLE_X;

#ifndef CAN1
	#define CAN1 CAN
#endif

CALFUNCTION(void, FC_CAL_Internal_CAN_Init_, (void))
{
	#if (MX_CAN_CHANNEL_X == 1)||(MX_CAN_CHANNEL_X == 2)
		// Setup the port pin mappings
		GPIO_InitTypeDef  GPIO_InitStruct;
		GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
		GPIO_InitStruct.Pull      = GPIO_NOPULL;
		GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_HIGH;
		GPIO_InitStruct.Pin       = 1 << MX_CAN_TX_PIN_X;
		GPIO_InitStruct.Alternate = MX_CAN_TX_AF_X;
		HAL_GPIO_Init(MX_CAN_TX_PORT_X, &GPIO_InitStruct);

		GPIO_InitStruct.Pin 	  = 1 << MX_CAN_RX_PIN_X;
		GPIO_InitStruct.Alternate = MX_CAN_RX_AF_X;
		HAL_GPIO_Init(MX_CAN_RX_PORT_X, &GPIO_InitStruct);
		
		// Setup defaults
		MX_CAN_RX_ACTIVE_BANKS_X = 0;
		MX_CAN_TX_EXID_X[0] = MX_CAN_EXID_X;
		MX_CAN_TX_EXID_X[1] = MX_CAN_EXID_X;
		MX_CAN_TX_EXID_X[2] = MX_CAN_EXID_X;

		#if (MX_CAN_CHANNEL_X == 2)
			__HAL_RCC_CAN2_CLK_ENABLE();
			MX_CAN_HANDLE_X.Instance = CAN2;
		#else
			__HAL_RCC_CAN1_CLK_ENABLE();
			MX_CAN_HANDLE_X.Instance = CAN1;
		#endif
		
		#define CAN_TOTAL_TQ  10
		#if   (MX_CAN_BUS_RATE_X == 3)
			// 1000kbs 
			MX_CAN_HANDLE_X.Init.Prescaler = (HAL_RCC_GetPCLK1Freq()/(1000000 * CAN_TOTAL_TQ));
		#elif (MX_CAN_BUS_RATE_X == 2)
			// 500kbs 
			MX_CAN_HANDLE_X.Init.Prescaler = (HAL_RCC_GetPCLK1Freq()/(500000 * CAN_TOTAL_TQ));
		#elif (MX_CAN_BUS_RATE_X == 1)
			// 250kbs 
			MX_CAN_HANDLE_X.Init.Prescaler = (HAL_RCC_GetPCLK1Freq()/(250000 * CAN_TOTAL_TQ));
		#elif (MX_CAN_BUS_RATE_X == 0)
			// 125kbs 
			MX_CAN_HANDLE_X.Init.Prescaler = (HAL_RCC_GetPCLK1Freq()/(125000 * CAN_TOTAL_TQ));
		#else
			// 125kbs 
			#warning "MX_CAN_BUS_RATE_X not defined, using test value"
			MX_CAN_HANDLE_X.Init.Prescaler = (HAL_RCC_GetPCLK1Freq()/(125000 * CAN_TOTAL_TQ));
		#endif
		#if   (MX_CAN_SJW_X == 0)
			MX_CAN_HANDLE_X.Init.SyncJumpWidth = CAN_SJW_1TQ;
		#elif (MX_CAN_SJW_X == 1)
			MX_CAN_HANDLE_X.Init.SyncJumpWidth = CAN_SJW_2TQ;
		#elif (MX_CAN_SJW_X == 2)
			MX_CAN_HANDLE_X.Init.SyncJumpWidth = CAN_SJW_3TQ;
		#elif (MX_CAN_SJW_X == 3)
			MX_CAN_HANDLE_X.Init.SyncJumpWidth = CAN_SJW_4TQ;
		#else
			#warning "MX_CAN_SJW_X not defined, using test value"
			MX_CAN_HANDLE_X.Init.SyncJumpWidth = CAN_SJW_2TQ;
		#endif
		#if   (MX_CAN_SAMPLE_X == 3)
			// Sample point 80%
			MX_CAN_HANDLE_X.Init.TimeSeg1 = CAN_BS1_7TQ;
			MX_CAN_HANDLE_X.Init.TimeSeg2 = CAN_BS2_2TQ;
		#elif (MX_CAN_SAMPLE_X == 2)
			// Sample point 70%
			MX_CAN_HANDLE_X.Init.TimeSeg1 = CAN_BS1_6TQ;
			MX_CAN_HANDLE_X.Init.TimeSeg2 = CAN_BS2_3TQ;
		#elif (MX_CAN_SAMPLE_X == 1)
			// Sample point 60% 
			MX_CAN_HANDLE_X.Init.TimeSeg1 = CAN_BS1_5TQ;
			MX_CAN_HANDLE_X.Init.TimeSeg2 = CAN_BS2_4TQ;
		#elif (MX_CAN_SAMPLE_X == 0)
			// Sample point 50%
			MX_CAN_HANDLE_X.Init.TimeSeg1 = CAN_BS1_4TQ;
			MX_CAN_HANDLE_X.Init.TimeSeg2 = CAN_BS2_5TQ;
		#else
			#warning "MX_CAN_SAMPLE_X not defined, using test value"
			// Sample point 50%
			MX_CAN_HANDLE_X.Init.TimeSeg1 = CAN_BS1_4TQ;
			MX_CAN_HANDLE_X.Init.TimeSeg2 = CAN_BS2_5TQ;
		#endif
		MX_CAN_HANDLE_X.Init.Mode = CAN_MODE_NORMAL;
		MX_CAN_HANDLE_X.Init.TimeTriggeredMode = DISABLE;
		MX_CAN_HANDLE_X.Init.AutoBusOff = DISABLE;
		MX_CAN_HANDLE_X.Init.AutoWakeUp = DISABLE;
		MX_CAN_HANDLE_X.Init.AutoRetransmission = DISABLE;
		MX_CAN_HANDLE_X.Init.ReceiveFifoLocked = DISABLE;
		MX_CAN_HANDLE_X.Init.TransmitFifoPriority = DISABLE;
		
		HAL_CAN_Init(&MX_CAN_HANDLE_X);
		
		// Preload transmit buffer 0 with the property set values (Note: ID Type, Std v Ext_Std, is a component property so not dynamically set)
		CALFUNCTION( , FC_CAL_Internal_CAN_SetTxIdent_, (0, MX_CAN_TXB0ID_X));
		CALFUNCTION( , FC_CAL_Internal_CAN_SetTxData_, (0, MX_CAN_TXB0LEN_X, MX_CAN_TXB0DB0_X, MX_CAN_TXB0DB1_X, MX_CAN_TXB0DB2_X, MX_CAN_TXB0DB3_X, MX_CAN_TXB0DB4_X, MX_CAN_TXB0DB5_X, MX_CAN_TXB0DB6_X, MX_CAN_TXB0DB7_X));
			
		// Preload transmit buffer 1 with the property set values (Note: ID Type, Std v Ext_Std, is a component property so not dynamically set)
		CALFUNCTION( , FC_CAL_Internal_CAN_SetTxIdent_, (1, MX_CAN_TXB1ID_X));
		CALFUNCTION( , FC_CAL_Internal_CAN_SetTxData_, (1, MX_CAN_TXB1LEN_X, MX_CAN_TXB1DB0_X, MX_CAN_TXB1DB1_X, MX_CAN_TXB1DB2_X, MX_CAN_TXB1DB3_X, MX_CAN_TXB1DB4_X, MX_CAN_TXB1DB5_X, MX_CAN_TXB1DB6_X, MX_CAN_TXB1DB7_X));
			
		// Preload transmit buffer 2 with the property set values (Note: ID Type, Std v Ext_Std, is a component property so not dynamically set)
		CALFUNCTION( , FC_CAL_Internal_CAN_SetTxIdent_, (2, MX_CAN_TXB2ID_X));
		CALFUNCTION( , FC_CAL_Internal_CAN_SetTxData_, (2, MX_CAN_TXB2LEN_X, MX_CAN_TXB2DB0_X, MX_CAN_TXB2DB1_X, MX_CAN_TXB2DB2_X, MX_CAN_TXB2DB3_X, MX_CAN_TXB2DB4_X, MX_CAN_TXB2DB5_X, MX_CAN_TXB2DB6_X, MX_CAN_TXB2DB7_X));
			
		// Set the receive buffer 0 accept configs (Mask, Filter etc)
		#if (MX_CAN_RXB0CFG_X == MX_CAN_REJECT_ALL)
			CALFUNCTION( , FC_CAL_Internal_CAN_SetRxMask_, (0, -1));
			CALFUNCTION( , FC_CAL_Internal_CAN_SetRxFilter_, (0, 0));
		#elif (MX_CAN_RXB0CFG_X == MX_CAN_USE_FILTERS)
			CALFUNCTION( , FC_CAL_Internal_CAN_SetRxMask_, (0, MX_CAN_RXM0_X));
			CALFUNCTION( , FC_CAL_Internal_CAN_SetRxFilter_, (0, MX_CAN_RXF0_X));
			CALFUNCTION( , FC_CAL_Internal_CAN_SetRxFilter_, (1, MX_CAN_RXF1_X));
		#else  // (MX_CAN_RXB0CFG_X == MX_CAN_ACCEPT_ALL)
			CALFUNCTION( , FC_CAL_Internal_CAN_SetRxMask_, (0, 0));
			CALFUNCTION( , FC_CAL_Internal_CAN_SetRxFilter_, (0, 0));
		#endif

		// Set the receive buffer 1 accept configs (Mask, Filter etc)
		#if (MX_CAN_RXB1CFG_X == MX_CAN_REJECT_ALL)
			CALFUNCTION( , FC_CAL_Internal_CAN_SetRxMask_, (1, -1));
			CALFUNCTION( , FC_CAL_Internal_CAN_SetRxFilter_, (2, 0));
		#elif (MX_CAN_RXB1CFG_X == MX_CAN_USE_FILTERS)
			CALFUNCTION( , FC_CAL_Internal_CAN_SetRxMask_, (1, MX_CAN_RXM1_X));
			CALFUNCTION( , FC_CAL_Internal_CAN_SetRxFilter_, (2, MX_CAN_RXF2_X));
			CALFUNCTION( , FC_CAL_Internal_CAN_SetRxFilter_, (3, MX_CAN_RXF3_X));
			CALFUNCTION( , FC_CAL_Internal_CAN_SetRxFilter_, (4, MX_CAN_RXF4_X));
			CALFUNCTION( , FC_CAL_Internal_CAN_SetRxFilter_, (5, MX_CAN_RXF5_X));
		#else  // (MX_CAN_RXB1CFG_X == MX_CAN_ACCEPT_ALL)
			CALFUNCTION( , FC_CAL_Internal_CAN_SetRxMask_, (1, 0));
			CALFUNCTION( , FC_CAL_Internal_CAN_SetRxFilter_, (2, 0));
		#endif
	
		HAL_CAN_Start(&MX_CAN_HANDLE_X);
	#endif
}

#endif	// MX_CAN_FDCAN

CALFUNCTION(void, FC_CAL_Internal_CAN_Uninit_, (void))
{
	#if (MX_CAN_CHANNEL_X == 1)||(MX_CAN_CHANNEL_X == 2)
	  #ifdef MX_CAN_FDCAN
		HAL_FDCAN_Stop(&MX_CAN_HANDLE_X);
		HAL_FDCAN_DeInit(&MX_CAN_HANDLE_X);
	  #else
		HAL_CAN_Stop(&MX_CAN_HANDLE_X);
		HAL_CAN_DeInit(&MX_CAN_HANDLE_X);
	  #endif
	#endif
}

CALFUNCTION(void, FC_CAL_Internal_CAN_SendBuffer_, (MX_UINT8 buffer))
{
	#if ((MX_CAN_CHANNEL_X == 1)||(MX_CAN_CHANNEL_X == 2)) && defined(MX_CAN_FDCAN)
		if (buffer < 3)
		{
			FDCAN_TxHeaderTypeDef TxHeader;
			MX_UINT32 dlc = MX_CAN_TX_DLC_X[buffer];

			if (dlc > 8)
				dlc = 8;
			TxHeader.Identifier = MX_CAN_TX_ID_X[buffer];
			TxHeader.IdType = (MX_CAN_TX_EXID_X[buffer]) ? FDCAN_EXTENDED_ID : FDCAN_STANDARD_ID;
			TxHeader.TxFrameType = FDCAN_DATA_FRAME;
			// Older HALs hold the DLC in bits 16-19
			TxHeader.DataLength = (FDCAN_DLC_BYTES_8 == 8U) ? dlc : (dlc << 16);
			TxHeader.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
			TxHeader.BitRateSwitch = FDCAN_BRS_OFF;
			TxHeader.FDFormat = FDCAN_CLASSIC_CAN;
			TxHeader.TxEventFifoControl = FDCAN_NO_TX_EVENTS;
			TxHeader.MessageMarker = 0;
			HAL_FDCAN_AddMessageToTxFifoQ(&MX_CAN_HANDLE_X, &TxHeader, MX_CAN_TX_DATA_X[buffer]);
		}
	#elif (MX_CAN_CHANNEL_X == 1)||(MX_CAN_CHANNEL_X == 2)
		if (buffer < 3)
		{
			CAN_TxHeaderTypeDef TxHeader;
			uint32_t TxMailbox = 0;
			
			if (MX_CAN_TX_EXID_X[buffer] == 0)
			{
				TxHeader.StdId = MX_CAN_TX_ID_X[buffer];
				TxHeader.ExtId = 0;
				TxHeader.IDE = CAN_ID_STD;
			}
			else
			{
				TxHeader.StdId = 0;
				TxHeader.ExtId = MX_CAN_TX_ID_X[buffer];
				TxHeader.IDE = CAN_ID_EXT;
			}
			TxHeader.RTR = CAN_RTR_DATA;
			TxHeader.DLC = MX_CAN_TX_DLC_X[buffer];
			TxHeader.TransmitGlobalTime = DISABLE;
			HAL_CAN_AddTxMessage(&MX_CAN_HANDLE_X, &TxHeader, MX_CAN_TX_DATA_X[buffer], &TxMailbox);
		}
	#endif
}

CALFUNCTION(MX_UINT8, FC_CAL_Internal_CAN_CheckRx_, (MX_UINT8 buffer))
{
/**
This function reads the message, if there is one, into the MX_CAN_RX_DATA_X buffer etc and returns 1, else 0
**/
	#if ((MX_CAN_CHANNEL_X == 1)||(MX_CAN_CHANNEL_X == 2)) && defined(MX_CAN_FDCAN)
		FDCAN_RxHeaderTypeDef RxHeader;
		MX_UINT8 data[64];			// HAL copies by DLC code, which can say up to 64 bytes
		MX_UINT32 fifo, dlc, i;

		buffer &= 1;
		fifo = (buffer) ? FDCAN_RX_FIFO1 : FDCAN_RX_FIFO0;
		if (HAL_FDCAN_GetRxFifoFillLevel(&MX_CAN_HANDLE_X, fifo))
		{
			if (HAL_FDCAN_GetRxMessage(&MX_CAN_HANDLE_X, fifo, &RxHeader, data) == HAL_OK)
			{
				dlc = (FDCAN_DLC_BYTES_8 == 8U) ? RxHeader.DataLength : (RxHeader.DataLength >> 16);
				if (dlc > 8)
					dlc = 8;
				for (i = 0; i < 8; i++)
					MX_CAN_RX_DATA_X[buffer][i] = data[i];
				MX_CAN_RX_DLC_X[buffer] = dlc;
				MX_CAN_RX_EXID_X[buffer] = (RxHeader.IdType == FDCAN_EXTENDED_ID) ? 1 : 0;
				MX_CAN_RX_ID_X[buffer] = RxHeader.Identifier;
				return 1;
			}
		}
	#elif (MX_CAN_CHANNEL_X == 1)||(MX_CAN_CHANNEL_X == 2)
		CAN_RxHeaderTypeDef RxHeader;
		uint32_t RxFifoFillLevel = HAL_CAN_GetRxFifoFillLevel(&MX_CAN_HANDLE_X, buffer);
		if (RxFifoFillLevel)
		{
			HAL_StatusTypeDef Status = HAL_CAN_GetRxMessage(&MX_CAN_HANDLE_X, buffer, &RxHeader, &MX_CAN_RX_DATA_X[buffer]);
			if (Status == HAL_OK)
			{
				// Read the data info the Flowcode buffers
				MX_CAN_RX_DLC_X[buffer] = RxHeader.DLC;
				if (RxHeader.IDE == CAN_ID_EXT)
				{
					MX_CAN_RX_EXID_X[buffer] = 1;
					MX_CAN_RX_ID_X[buffer] = RxHeader.ExtId;
				}
				else
				{
					MX_CAN_RX_EXID_X[buffer] = 0;
					MX_CAN_RX_ID_X[buffer] = RxHeader.StdId;
				}
				return 1;
			}
		}
	#endif
	return 0;
}

CALFUNCTION(void, FC_CAL_Internal_CAN_SetTxData_, (MX_UINT8 buffer, MX_UINT8 data_cnt, MX_UINT8 d0, MX_UINT8 d1, MX_UINT8 d2, MX_UINT8 d3, MX_UINT8 d4, MX_UINT8 d5, MX_UINT8 d6, MX_UINT8 d7))
{
	#if (MX_CAN_CHANNEL_X == 1)||(MX_CAN_CHANNEL_X == 2)
	if (buffer < 3)
	{
		MX_CAN_TX_DLC_X[buffer] = data_cnt;
		MX_CAN_TX_DATA_X[buffer][0] = d0;
		MX_CAN_TX_DATA_X[buffer][1] = d1;
		MX_CAN_TX_DATA_X[buffer][2] = d2;
		MX_CAN_TX_DATA_X[buffer][3] = d3;
		MX_CAN_TX_DATA_X[buffer][4] = d4;
		MX_CAN_TX_DATA_X[buffer][5] = d5;
		MX_CAN_TX_DATA_X[buffer][6] = d6;
		MX_CAN_TX_DATA_X[buffer][7] = d7;
	}
	#endif
}

CALFUNCTION(void, FC_CAL_Internal_CAN_SetTxIdentStd_, (MX_UINT8 buffer, MX_UINT8 hi, MX_UINT8 lo))
{
	#if (MX_CAN_CHANNEL_X == 1)||(MX_CAN_CHANNEL_X == 2)
		if (buffer < 3)
		{
			MX_CAN_TX_EXID_X[buffer] = 0;
			MX_CAN_TX_ID_X[buffer] = (hi << 8) + lo;
		}
	#endif
}

CALFUNCTION(void, FC_CAL_Internal_CAN_SetTxIdentExd_, (MX_UINT8 buffer, MX_UINT8 id3, MX_UINT8 id2, MX_UINT8 id1, MX_UINT8 id0))
{
	#if (MX_CAN_CHANNEL_X == 1)||(MX_CAN_CHANNEL_X == 2)
		if (buffer < 3)
		{
			MX_CAN_TX_EXID_X[buffer] = 1;
			MX_CAN_TX_ID_X[buffer] = ((MX_UINT32)id3 << 24) | ((MX_UINT32)id2 << 16) | ((MX_UINT32)id1 << 8) | ((MX_UINT32)id0) ;
		}
	#endif
}

CALFUNCTION(void, FC_CAL_Internal_CAN_SetRxFilterStd_, (MX_UINT8 filter, MX_UINT8 hi, MX_UINT8 lo))
{
	#if (MX_CAN_CHANNEL_X == 1)||(MX_CAN_CHANNEL_X == 2)
		MX_UINT32 id = ((MX_UINT16)hi << 8) | lo ;
		CALFUNCTION( , FC_CAL_Internal_CAN_SetRxFilter_, (filter, id));
	#endif
}

CALFUNCTION(void, FC_CAL_Internal_CAN_SetRxFilterExd_, (MX_UINT8 filter, MX_UINT8 id3, MX_UINT8 id2, MX_UINT8 id1, MX_UINT8 id0))
{
	#if (MX_CAN_CHANNEL_X == 1)||(MX_CAN_CHANNEL_X == 2)
		MX_UINT32 id = ((MX_UINT32)id3 << 24) | ((MX_UINT32)id2 << 16) | ((MX_UINT32)id1 << 8) | id0 ;
		CALFUNCTION( , FC_CAL_Internal_CAN_SetRxFilter_, (filter, id));
	#endif
}

CALFUNCTION(void, FC_CAL_Internal_CAN_SetRxMaskStd_, (MX_UINT8 mask, MX_UINT8 hi, MX_UINT8 lo))
{
	#if (MX_CAN_CHANNEL_X == 1)||(MX_CAN_CHANNEL_X == 2)
		MX_UINT32 id = ((MX_UINT16)hi << 8) | lo ;
		CALFUNCTION( , FC_CAL_Internal_CAN_SetRxMask_, (mask, id));
	#endif
}

CALFUNCTION(void, FC_CAL_Internal_CAN_SetRxMaskExd_, (MX_UINT8 mask, MX_UINT8 id3, MX_UINT8 id2, MX_UINT8 id1, MX_UINT8 id0))
{
	#if (MX_CAN_CHANNEL_X == 1)||(MX_CAN_CHANNEL_X == 2)
		MX_UINT32 id = ((MX_UINT32)id3 << 24) | ((MX_UINT32)id2 << 16) | ((MX_UINT32)id1 << 8) | id0 ;
		CALFUNCTION( , FC_CAL_Internal_CAN_SetRxMask_, (mask, id));
	#endif
}

/***************************************************************************************
These Receiver Mask and Filter functions
maintain the same API for the Flowcode CAN component
as for the MCP2515 external controller, hence:
Receive Buffer (aka fifo) 0 is associated with Mask 0 and Filter (aka bank) 0, 1
Receive Buffer (aka fifo) 1 is associated with Mask 1 and Filter (aka bank) 2, 3, 4, 5
****************************************************************************************/
CALFUNCTION(void, FC_CAL_Internal_CAN_SetRxBank_, (MX_UINT8 bank))
{
	#if ((MX_CAN_CHANNEL_X == 1)||(MX_CAN_CHANNEL_X == 2)) && defined(MX_CAN_FDCAN)
		FDCAN_FilterTypeDef FilterConfig = {0};
		MX_UINT32 mask = MX_CAN_RX_MASK_X[(bank < 2) ? 0 : 1];
		MX_UINT32 filter = MX_CAN_RX_FILTER_X[bank];

		// Classic filter: accepted when (ID & FilterID2) == (FilterID1 & FilterID2)
		FilterConfig.FilterIndex = bank;
		FilterConfig.FilterType = FDCAN_FILTER_MASK;
		FilterConfig.FilterConfig = (bank < 2) ? FDCAN_FILTER_TO_RXFIFO0 : FDCAN_FILTER_TO_RXFIFO1;
		FilterConfig.IdType = FDCAN_STANDARD_ID;
		FilterConfig.FilterID1 = filter & 0x7FF;
		FilterConfig.FilterID2 = mask & 0x7FF;
		HAL_FDCAN_ConfigFilter(&MX_CAN_HANDLE_X, &FilterConfig);
		FilterConfig.IdType = FDCAN_EXTENDED_ID;
		FilterConfig.FilterID1 = filter & 0x1FFFFFFF;
		FilterConfig.FilterID2 = mask & 0x1FFFFFFF;
		HAL_FDCAN_ConfigFilter(&MX_CAN_HANDLE_X, &FilterConfig);
		MX_CAN_RX_ACTIVE_BANKS_X |= (1<<bank);
	#elif (MX_CAN_CHANNEL_X == 1)||(MX_CAN_CHANNEL_X == 2)
		CAN_FilterTypeDef FilterConfig;
		MX_UINT8 maskidx = (bank < 2) ? 0 : 1;		// mask 0 for banks 0,1 and mask 1 for 2-5
		FilterConfig.FilterIdHigh = (MX_CAN_RX_FILTER_X[bank] >> 16) & 0xFFFF;
		FilterConfig.FilterIdLow = MX_CAN_RX_FILTER_X[bank] & 0xFFFF;
		FilterConfig.FilterMaskIdHigh = (MX_CAN_RX_MASK_X[maskidx] >> 16) & 0xFFFF;
		FilterConfig.FilterMaskIdLow = MX_CAN_RX_MASK_X[maskidx] & 0xFFFF;
		FilterConfig.FilterFIFOAssignment = (bank < 2)?CAN_RX_FIFO0:CAN_RX_FIFO1;	// As above note
		#if (MX_CAN_CHANNEL_X == 1)
			FilterConfig.FilterBank = bank;					// Banks start at 0 for CAN channel 1
		#else
			FilterConfig.FilterBank = bank + 14;			// Banks start at 14 for CAN channel 2
		#endif
		FilterConfig.FilterMode = CAN_FILTERMODE_IDMASK;	// Forces use of mask and filter
		FilterConfig.FilterScale = CAN_FILTERSCALE_32BIT;	// Forces one filter per bank (to keep things simple!)
		FilterConfig.FilterActivation = CAN_FILTER_ENABLE;
		FilterConfig.SlaveStartFilterBank = 14;
		HAL_CAN_ConfigFilter(&MX_CAN_HANDLE_X, &FilterConfig);
		MX_CAN_RX_ACTIVE_BANKS_X |= (1<<bank);
	#endif
}

CALFUNCTION(void, FC_CAL_Internal_CAN_SetRxMask_, (MX_UINT8 mask, MX_UINT32 id))
{
	#if (MX_CAN_CHANNEL_X == 1)||(MX_CAN_CHANNEL_X == 2)
		switch (mask)
		{
			case 0:
				MX_CAN_RX_MASK_X[0] = id;
				if (MX_CAN_RX_ACTIVE_BANKS_X & (1<<0)) CALFUNCTION( , FC_CAL_Internal_CAN_SetRxBank_, (0));
				if (MX_CAN_RX_ACTIVE_BANKS_X & (1<<1)) CALFUNCTION( , FC_CAL_Internal_CAN_SetRxBank_, (1));
				break;
			case 1:
				MX_CAN_RX_MASK_X[1] = id;
				if (MX_CAN_RX_ACTIVE_BANKS_X & (1<<2)) CALFUNCTION( , FC_CAL_Internal_CAN_SetRxBank_, (2));
				if (MX_CAN_RX_ACTIVE_BANKS_X & (1<<3)) CALFUNCTION( , FC_CAL_Internal_CAN_SetRxBank_, (3));
				if (MX_CAN_RX_ACTIVE_BANKS_X & (1<<4)) CALFUNCTION( , FC_CAL_Internal_CAN_SetRxBank_, (4));
				if (MX_CAN_RX_ACTIVE_BANKS_X & (1<<5)) CALFUNCTION( , FC_CAL_Internal_CAN_SetRxBank_, (5));
				break;
		}
	#endif
}

CALFUNCTION(void, FC_CAL_Internal_CAN_SetRxFilter_, (MX_UINT8 filter, MX_UINT32 id))
{
	#if (MX_CAN_CHANNEL_X == 1)||(MX_CAN_CHANNEL_X == 2)
		if (filter < 6)
		{
			MX_CAN_RX_FILTER_X[filter] = id;
			CALFUNCTION( , FC_CAL_Internal_CAN_SetRxBank_, (filter));
		}
	#endif
}

CALFUNCTION(void, FC_CAL_Internal_CAN_SetTxIdent_, (MX_UINT8 buffer, MX_UINT32 id))
{
	#if (MX_CAN_CHANNEL_X == 1)||(MX_CAN_CHANNEL_X == 2)
		if (buffer < 3)
		{
			// This function assumes component property sets Std/Ext mode for ID
			MX_CAN_TX_EXID_X[buffer] = MX_CAN_EXID_X;
			MX_CAN_TX_ID_X[buffer] = id;
		}
	#endif
}

CALFUNCTION(MX_UINT32, FC_CAL_Internal_CAN_GetRxIdent_, (MX_UINT8 buffer))
{
	return MX_CAN_RX_ID_X[buffer & 1];
}

CALFUNCTION(MX_UINT8, FC_CAL_Internal_CAN_GetRxDataCount_, (MX_UINT8 buffer))
{
	return (MX_CAN_RX_DLC_X[buffer & 1]);
}

CALFUNCTION(MX_UINT8, FC_CAL_Internal_CAN_GetRxData_, (MX_UINT8 buffer, MX_UINT8 index))
{
	return (MX_CAN_RX_DATA_X[buffer & 1][index & 7]);
}





