// CRC: 675B15CA0DE03A7497A65F03351863B93D8DFBB3B6960DACF67DB601F837E3BE32EDF69067A133BBE6AB16F4A0496FD1186EF292F6E67B0826724E02FB1A521316B7C00C5C2A7C42ED1C6AE80F0EBC612BBB7B1CC80F12CBA9B11F738DF98E1513601279D480AAAAFCF51200FF745350317E981B2772BCA577DEA2E05E59F4A7406E948489D4E57C344C05A318972110C2D83516871D323E5F53EBE6FF5E6557E0CF0B44255A38AAF21683EA05DCB2EDA72BDA3A5A4AAF70549D34A0D5AD11F3D685E1DED3C67D8DF0ABD36D80DF6A2E16A454EA3103C63BFA0264F21FD71235929CCCA4409E3163
// REVISION: 5.0
// GUID: F0238A3A-46F7-49D4-8D24-218367C65E26
// DATE: 11\12\2026
// DIR: CAL\STARM\STARM_CAL_ADC.c
/*********************************************************************
 *                  Flowcode CAL ADC File
 *
 * File: STARM_CAL_ADC.c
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
 * 071226 | -- | Type 6: STM32H74x/H75x ADC (per_ck clock, calibration, _C pads)
 * 111226 | -- | Type 6: channels 22 (PF13, ADC2 INP2) and 23 (PF3, ADC3 INP5) for the Nicla Vision
 */


//ADC Function Prototypes
CALFUNCTION(void, FC_CAL_ADC_Enable_, (MX_UINT8 Channel, MX_UINT8 Conv_Speed, MX_UINT8 Vref, MX_UINT8 T_Charge));
CALFUNCTION(MX_UINT16, FC_CAL_ADC_Sample_, (MX_UINT8 Sample_Mode));
CALFUNCTION(void, FC_CAL_ADC_Disable_, (void));



/* ADC handler declaration */
ADC_HandleTypeDef		MX_ADC_HANDLE;
ADC_ChannelConfTypeDef	MX_ADC_CH_CONF;
GPIO_InitTypeDef		MX_GPIO_INIT_STRUCT;

uint32_t MX_TEMP_MODER, MX_TEMP_OTYPER, MX_TEMP_OSPEEDR, MX_TEMP_PUPDR, MX_TEMP_AFRH, MX_TEMP_AFRL;

GPIO_TypeDef*	MX_ADC_PORT_X = GPIOA;
uint32_t		MX_ADC_PIN_X = 0;


#ifdef MX_ADC_TYPE_1
/*******************************************************************************************
* ADC Type 1 Supported Devices  STM32F2, STM32F4
*******************************************************************************************/
	CALFUNCTION(void, FC_CAL_ADC_Enable_, (MX_UINT8 Channel, MX_UINT8 Conv_Speed, MX_UINT8 Vref, MX_UINT8 T_Charge))
	{
		switch (Channel)
		{
			case 0:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 0; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_0; break;
			case 1:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 1; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_1; break;
			case 2:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 2; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_2; break;
			case 3:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 3; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_3; break;
			case 4:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 4; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_4; break;
			case 5:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 5; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_5; break;
			case 6:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 6; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_6; break;
			case 7:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 7; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_7; break;
			case 8:  MX_ADC_PORT_X = GPIOB; MX_ADC_PIN_X = 0; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_8; break;
			case 9:  MX_ADC_PORT_X = GPIOB; MX_ADC_PIN_X = 1; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_9; break;
			case 10: MX_ADC_PORT_X = GPIOC; MX_ADC_PIN_X = 0; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_10; break;
			case 11: MX_ADC_PORT_X = GPIOC; MX_ADC_PIN_X = 1; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_11; break;
			case 12: MX_ADC_PORT_X = GPIOC; MX_ADC_PIN_X = 2; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_12; break;
			case 13: MX_ADC_PORT_X = GPIOC; MX_ADC_PIN_X = 3; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_13; break;
			case 14: MX_ADC_PORT_X = GPIOC; MX_ADC_PIN_X = 4; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_14; break;
			case 15: MX_ADC_PORT_X = GPIOC; MX_ADC_PIN_X = 5; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_15; break;
		}

		/*##-1- Configure the ADC peripheral #######################################*/

		#if (MX_ADC_NUM == 1)
			__HAL_RCC_ADC1_CLK_ENABLE();
			MX_ADC_HANDLE.Instance = ADC1;
		#endif

		#if (MX_ADC_NUM == 2)
			__HAL_RCC_ADC2_CLK_ENABLE();
			MX_ADC_HANDLE.Instance = ADC2;
		#endif

		#if (MX_ADC_NUM == 3)
			__HAL_RCC_ADC3_CLK_ENABLE();
			MX_ADC_HANDLE.Instance = ADC3;
		#endif

		if (Conv_Speed == 2)
			MX_ADC_HANDLE.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV2;
		else if (Conv_Speed == 4)
			MX_ADC_HANDLE.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;
		else if (Conv_Speed == 6)
			MX_ADC_HANDLE.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV6;
		else
			MX_ADC_HANDLE.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV8;

		MX_ADC_HANDLE.Init.Resolution = ADC_RESOLUTION_12B;
		MX_ADC_HANDLE.Init.ScanConvMode = DISABLE;
		MX_ADC_HANDLE.Init.ContinuousConvMode = DISABLE;
		MX_ADC_HANDLE.Init.DiscontinuousConvMode = DISABLE;
		MX_ADC_HANDLE.Init.NbrOfDiscConversion = 0;
		MX_ADC_HANDLE.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_RISING;
		MX_ADC_HANDLE.Init.ExternalTrigConv = ADC_SOFTWARE_START;
		MX_ADC_HANDLE.Init.DataAlign = ADC_DATAALIGN_RIGHT;
		MX_ADC_HANDLE.Init.NbrOfConversion = 1;
		MX_ADC_HANDLE.Init.DMAContinuousRequests = DISABLE;
		MX_ADC_HANDLE.Init.EOCSelection = ENABLE;

		/*##-2- Configure ADC regular channel ######################################*/
		MX_ADC_CH_CONF.Rank = 1;
		MX_ADC_CH_CONF.Offset = 0;
		if (T_Charge > 144)
		MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_480CYCLES;
		else if (T_Charge > 112)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_144CYCLES;
		else if (T_Charge > 84)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_112CYCLES;
		else if (T_Charge > 56)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_84CYCLES;
		else if (T_Charge > 28)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_56CYCLES;
		else if (T_Charge > 15)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_28CYCLES;
		else if (T_Charge > 3)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_15CYCLES;
		else
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_3CYCLES;

		// ##-2- Save current GPIO ##########################################
		MX_TEMP_MODER = MX_ADC_PORT_X->MODER;
		MX_TEMP_OTYPER = MX_ADC_PORT_X->OTYPER;
		MX_TEMP_OSPEEDR = MX_ADC_PORT_X->OSPEEDR;
		MX_TEMP_PUPDR = MX_ADC_PORT_X->PUPDR;
		MX_TEMP_AFRH = MX_ADC_PORT_X->AFR[0];
		MX_TEMP_AFRL = MX_ADC_PORT_X->AFR[1];

		// ##-2- Configure peripheral GPIO ##########################################
		MX_GPIO_INIT_STRUCT.Pin = 1 << MX_ADC_PIN_X;
		MX_GPIO_INIT_STRUCT.Mode = GPIO_MODE_ANALOG;
		MX_GPIO_INIT_STRUCT.Pull = GPIO_NOPULL;
		HAL_GPIO_Init(MX_ADC_PORT_X, &MX_GPIO_INIT_STRUCT);

		HAL_ADC_Init(&MX_ADC_HANDLE);
	}


	CALFUNCTION(MX_UINT16, FC_CAL_ADC_Sample_, (MX_UINT8 Sample_Mode))
	{
		MX_UINT16 iRetVal = 0;

		if (HAL_ADC_ConfigChannel(&MX_ADC_HANDLE, &MX_ADC_CH_CONF) == HAL_OK)
		{
			if (HAL_ADC_Start(&MX_ADC_HANDLE) == HAL_OK)
			{
				if (HAL_ADC_PollForConversion(&MX_ADC_HANDLE, 100) == HAL_OK)
				{
					iRetVal = HAL_ADC_GetValue(&MX_ADC_HANDLE);
					if(!Sample_Mode)
						iRetVal >>= 4;
				}
			}
		}
		return (iRetVal);
	}

	CALFUNCTION(void, FC_CAL_ADC_Disable_, ())
	{

		MX_GPIO_INIT_STRUCT.Pin = 1 << MX_ADC_PIN_X;
		MX_GPIO_INIT_STRUCT.Mode = (MX_TEMP_MODER >> (MX_ADC_PIN_X << 1)) & 0x03;
		MX_GPIO_INIT_STRUCT.Mode |= (((MX_TEMP_OTYPER >> MX_ADC_PIN_X) & 0x01) << 2);
		MX_GPIO_INIT_STRUCT.Speed |= (MX_TEMP_OSPEEDR >> (MX_ADC_PIN_X << 1)) & 0x03;
		MX_GPIO_INIT_STRUCT.Pull = (MX_TEMP_PUPDR >> (MX_ADC_PIN_X << 1)) & 0x03;

		if(MX_ADC_PIN_X > 0x07)
		{
			MX_ADC_PIN_X -= 7;
			MX_GPIO_INIT_STRUCT.Alternate = (MX_TEMP_AFRH >> (MX_ADC_PIN_X << 2)) & 0x0f;
		} else {
			MX_GPIO_INIT_STRUCT.Alternate = (MX_TEMP_AFRL >> (MX_ADC_PIN_X << 2)) & 0x0f;
		}

		HAL_GPIO_Init(MX_ADC_PORT_X, &MX_GPIO_INIT_STRUCT);
	}

	#ifdef MX_ADC_TOUCH

	#warning "ADC Touch not yet supported on this device"

	#endif // MX_ADC_TOUCH


#elif defined MX_ADC_TYPE_2
/*******************************************************************************************
* ADC Type 2 Supported Devices  STM32F0
*******************************************************************************************/
	CALFUNCTION(void, FC_CAL_ADC_Enable_, (MX_UINT8 Channel, MX_UINT8 Conv_Speed, MX_UINT8 Vref, MX_UINT8 T_Charge))
	{
		switch (Channel)
		{
			case 0:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 0; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_0; break;
			case 1:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 1; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_1; break;
			case 2:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 2; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_2; break;
			case 3:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 3; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_3; break;
			case 4:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 4; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_4; break;
			case 5:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 5; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_5; break;
			case 6:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 6; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_6; break;
			case 7:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 7; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_7; break;
			case 8:  MX_ADC_PORT_X = GPIOB; MX_ADC_PIN_X = 0; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_8; break;
			case 9:  MX_ADC_PORT_X = GPIOB; MX_ADC_PIN_X = 1; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_9; break;
			case 10: MX_ADC_PORT_X = GPIOC; MX_ADC_PIN_X = 0; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_10; break;
			case 11: MX_ADC_PORT_X = GPIOC; MX_ADC_PIN_X = 1; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_11; break;
			case 12: MX_ADC_PORT_X = GPIOC; MX_ADC_PIN_X = 2; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_12; break;
			case 13: MX_ADC_PORT_X = GPIOC; MX_ADC_PIN_X = 3; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_13; break;
			case 14: MX_ADC_PORT_X = GPIOC; MX_ADC_PIN_X = 4; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_14; break;
			case 15: MX_ADC_PORT_X = GPIOC; MX_ADC_PIN_X = 5; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_15; break;
		}

		/*##-1- Configure the ADC peripheral #######################################*/

		#if (MX_ADC_NUM == 1)
			__HAL_RCC_ADC1_CLK_ENABLE();
			MX_ADC_HANDLE.Instance = ADC1;
		#endif

		#if (MX_ADC_NUM == 2)
			__HAL_RCC_ADC2_CLK_ENABLE();
			MX_ADC_HANDLE.Instance = ADC2;
		#endif

		#if (MX_ADC_NUM == 3)
			__HAL_RCC_ADC3_CLK_ENABLE();
			MX_ADC_HANDLE.Instance = ADC3;
		#endif

		if (Conv_Speed == 2)
			MX_ADC_HANDLE.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV2;
		else // if (Conv_Speed == 4)
			MX_ADC_HANDLE.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;

		MX_ADC_HANDLE.Init.Resolution = ADC_RESOLUTION_12B;
		MX_ADC_HANDLE.Init.ScanConvMode = DISABLE;
		MX_ADC_HANDLE.Init.ContinuousConvMode = DISABLE;
		MX_ADC_HANDLE.Init.DiscontinuousConvMode = DISABLE;
		MX_ADC_HANDLE.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_RISING;
		MX_ADC_HANDLE.Init.ExternalTrigConv = ADC_SOFTWARE_START;
		MX_ADC_HANDLE.Init.DataAlign = ADC_DATAALIGN_RIGHT;
		MX_ADC_HANDLE.Init.DMAContinuousRequests = DISABLE;
		MX_ADC_HANDLE.Init.EOCSelection = ENABLE;
		MX_ADC_HANDLE.Init.LowPowerAutoWait = DISABLE;
		MX_ADC_HANDLE.Init.LowPowerAutoPowerOff = DISABLE;
		MX_ADC_HANDLE.Init.Overrun = ADC_OVR_DATA_PRESERVED;

		/*##-2- Configure ADC regular channel ######################################*/
		MX_ADC_CH_CONF.Rank = ADC_RANK_CHANNEL_NUMBER;
		if (T_Charge > 71)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_239CYCLES_5;
		else if (T_Charge > 55)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_71CYCLES_5;
		else if (T_Charge > 41)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_55CYCLES_5;
		else if (T_Charge > 28)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_41CYCLES_5;
		else if (T_Charge > 13)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_28CYCLES_5;
		else if (T_Charge > 7)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_13CYCLES_5;
		else if (T_Charge > 1)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_7CYCLES_5;
		else
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;

		// ##-2- Save current GPIO ##########################################
		MX_TEMP_MODER = MX_ADC_PORT_X->MODER;
		MX_TEMP_OTYPER = MX_ADC_PORT_X->OTYPER;
		MX_TEMP_OSPEEDR = MX_ADC_PORT_X->OSPEEDR;
		MX_TEMP_PUPDR = MX_ADC_PORT_X->PUPDR;
		MX_TEMP_AFRH = MX_ADC_PORT_X->AFR[0];
		MX_TEMP_AFRL = MX_ADC_PORT_X->AFR[1];

		// ##-2- Configure peripheral GPIO ##########################################
		MX_GPIO_INIT_STRUCT.Pin = 1 << MX_ADC_PIN_X;
		MX_GPIO_INIT_STRUCT.Mode = GPIO_MODE_ANALOG;
		MX_GPIO_INIT_STRUCT.Pull = GPIO_NOPULL;
		HAL_GPIO_Init(MX_ADC_PORT_X, &MX_GPIO_INIT_STRUCT);

		HAL_ADC_Init(&MX_ADC_HANDLE);
	}


	CALFUNCTION(MX_UINT16, FC_CAL_ADC_Sample_, (MX_UINT8 Sample_Mode))
	{
		MX_UINT16 iRetVal = 0;

		if (HAL_ADC_ConfigChannel(&MX_ADC_HANDLE, &MX_ADC_CH_CONF) == HAL_OK)
		{
			if (HAL_ADC_Start(&MX_ADC_HANDLE) == HAL_OK)
			{
				if (HAL_ADC_PollForConversion(&MX_ADC_HANDLE, 100) == HAL_OK)
				{
		iRetVal = HAL_ADC_GetValue(&MX_ADC_HANDLE);
		if(!Sample_Mode)
			iRetVal >>= 4;
				}
			}
		}
		return (iRetVal);
	}

	CALFUNCTION(void, FC_CAL_ADC_Disable_, ())
	{

		MX_GPIO_INIT_STRUCT.Pin = 1 << MX_ADC_PIN_X;
		MX_GPIO_INIT_STRUCT.Mode = (MX_TEMP_MODER >> (MX_ADC_PIN_X << 1)) & 0x03;
		MX_GPIO_INIT_STRUCT.Mode |= (((MX_TEMP_OTYPER >> MX_ADC_PIN_X) & 0x01) << 2);
		MX_GPIO_INIT_STRUCT.Speed |= (MX_TEMP_OSPEEDR >> (MX_ADC_PIN_X << 1)) & 0x03;
		MX_GPIO_INIT_STRUCT.Pull = (MX_TEMP_PUPDR >> (MX_ADC_PIN_X << 1)) & 0x03;

		if(MX_ADC_PIN_X > 0x07)
		{
			MX_ADC_PIN_X -= 7;
			MX_GPIO_INIT_STRUCT.Alternate = (MX_TEMP_AFRH >> (MX_ADC_PIN_X << 2)) & 0x0f;
		} else {
			MX_GPIO_INIT_STRUCT.Alternate = (MX_TEMP_AFRL >> (MX_ADC_PIN_X << 2)) & 0x0f;
		}

		HAL_GPIO_Init(MX_ADC_PORT_X, &MX_GPIO_INIT_STRUCT);

		MX_ADC_CH_CONF.Rank = ADC_RANK_NONE;
		HAL_ADC_ConfigChannel(&MX_ADC_HANDLE, &MX_ADC_CH_CONF);
	}

	#ifdef MX_ADC_TOUCH

	#warning "ADC Touch not yet supported on this device"

	#endif // MX_ADC_TOUCH

#elif defined MX_ADC_TYPE_3
/*******************************************************************************************
* ADC Type 3 Supported Devices  STM32F3
*******************************************************************************************/
	CALFUNCTION(void, FC_CAL_ADC_Enable_, (MX_UINT8 Channel, MX_UINT8 Conv_Speed, MX_UINT8 Vref, MX_UINT8 T_Charge))
	{
		switch (Channel)
		{
			case 1:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 0; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_1; break;
			case 2:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 1; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_2; break;
			case 3:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 2; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_3; break;
			case 4:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 3; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_4; break;
			case 5:  MX_ADC_PORT_X = GPIOF; MX_ADC_PIN_X = 4; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_5; break;
			case 6:  MX_ADC_PORT_X = GPIOC; MX_ADC_PIN_X = 0; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_6; break;
			case 7:  MX_ADC_PORT_X = GPIOC; MX_ADC_PIN_X = 1; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_7; break;
			case 8:  MX_ADC_PORT_X = GPIOC; MX_ADC_PIN_X = 2; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_8; break;
			case 9:  MX_ADC_PORT_X = GPIOC; MX_ADC_PIN_X = 3; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_9; break;
			//case 10: MX_ADC_PORT_X = GPIOF; MX_ADC_PIN_X = 2; break;
			case 11:  MX_ADC_PORT_X = GPIOB; MX_ADC_PIN_X = 0; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_11; break;
			case 12:  MX_ADC_PORT_X = GPIOB; MX_ADC_PIN_X = 1; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_12; break;
			case 13:  MX_ADC_PORT_X = GPIOB; MX_ADC_PIN_X = 13; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_13; break;
			//case 14:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 3; break;
			//case 15:  MX_ADC_PORT_X = GPIOF; MX_ADC_PIN_X = 4; break;
			//default:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 0; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_0; break;
		}

		/*##-1- Configure the ADC peripheral #######################################*/

		#if (MX_ADC_NUM == 1)
			__HAL_RCC_ADC1_CLK_ENABLE();
			MX_ADC_HANDLE.Instance = ADC1;
		#endif

		#if (MX_ADC_NUM == 2)
			__HAL_RCC_ADC2_CLK_ENABLE();
			MX_ADC_HANDLE.Instance = ADC2;
		#endif

		#if (MX_ADC_NUM == 3)
			__HAL_RCC_ADC3_CLK_ENABLE();
			MX_ADC_HANDLE.Instance = ADC3;
		#endif

		if(Conv_Speed == 1)
			MX_ADC_HANDLE.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV1;
		else if (Conv_Speed == 2)
			MX_ADC_HANDLE.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV2;
		else
			MX_ADC_HANDLE.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;

		MX_ADC_HANDLE.Init.Resolution = ADC_RESOLUTION_12B;
		MX_ADC_HANDLE.Init.ScanConvMode = DISABLE;
		MX_ADC_HANDLE.Init.ContinuousConvMode = DISABLE;
		MX_ADC_HANDLE.Init.DiscontinuousConvMode = DISABLE;
		MX_ADC_HANDLE.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_RISING;
		MX_ADC_HANDLE.Init.ExternalTrigConv = ADC_SOFTWARE_START;
		MX_ADC_HANDLE.Init.DataAlign = ADC_DATAALIGN_RIGHT;
		MX_ADC_HANDLE.Init.DMAContinuousRequests = DISABLE;
		MX_ADC_HANDLE.Init.EOCSelection = ENABLE;
		MX_ADC_HANDLE.Init.LowPowerAutoWait = DISABLE;
		// MX_ADC_HANDLE.Init.LowPowerAutoPowerOff = DISABLE;
		MX_ADC_HANDLE.Init.Overrun = ADC_OVR_DATA_PRESERVED;

		/*##-2- Configure ADC regular channel ######################################*/
		MX_ADC_CH_CONF.Rank = ADC_REGULAR_RANK_1;

		if (T_Charge > 300)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_601CYCLES_5;
		else if (T_Charge > 120)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_181CYCLES_5;
		else if (T_Charge > 40)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_61CYCLES_5;
		else if (T_Charge > 13)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_19CYCLES_5;
		else if (T_Charge > 5)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_7CYCLES_5;
		else if (T_Charge > 2)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_4CYCLES_5;
		else if (T_Charge > 1)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_2CYCLES_5;
		else
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;

  		// ##-2- Save current GPIO ##########################################
		MX_TEMP_MODER = MX_ADC_PORT_X->MODER;
		MX_TEMP_OTYPER = MX_ADC_PORT_X->OTYPER;
		MX_TEMP_OSPEEDR = MX_ADC_PORT_X->OSPEEDR;
		MX_TEMP_PUPDR = MX_ADC_PORT_X->PUPDR;
		MX_TEMP_AFRH = MX_ADC_PORT_X->AFR[0];
		MX_TEMP_AFRL = MX_ADC_PORT_X->AFR[1];

		// ##-2- Configure peripheral GPIO ##########################################
		MX_GPIO_INIT_STRUCT.Pin = 1 << MX_ADC_PIN_X;
		MX_GPIO_INIT_STRUCT.Mode = GPIO_MODE_ANALOG;
		MX_GPIO_INIT_STRUCT.Pull = GPIO_NOPULL;
		HAL_GPIO_Init(MX_ADC_PORT_X, &MX_GPIO_INIT_STRUCT);

		HAL_ADC_Init(&MX_ADC_HANDLE);
	}


	CALFUNCTION(MX_UINT16, FC_CAL_ADC_Sample_, (MX_UINT8 Sample_Mode))
	{
		MX_UINT16 iRetVal = 0;

		if (HAL_ADC_ConfigChannel(&MX_ADC_HANDLE, &MX_ADC_CH_CONF) == HAL_OK)
		{
			if (HAL_ADC_Start(&MX_ADC_HANDLE) == HAL_OK)
			{
				if (HAL_ADC_PollForConversion(&MX_ADC_HANDLE, 100) == HAL_OK)
				{
					iRetVal = HAL_ADC_GetValue(&MX_ADC_HANDLE);
					if(!Sample_Mode)
						iRetVal >>= 4;
				}
			}
		}
		return (iRetVal);
	}

	CALFUNCTION(void, FC_CAL_ADC_Disable_, ())
	{

		MX_GPIO_INIT_STRUCT.Pin = 1 << MX_ADC_PIN_X;
		MX_GPIO_INIT_STRUCT.Mode = (MX_TEMP_MODER >> (MX_ADC_PIN_X << 1)) & 0x03;
		MX_GPIO_INIT_STRUCT.Mode |= (((MX_TEMP_OTYPER >> MX_ADC_PIN_X) & 0x01) << 2);
		MX_GPIO_INIT_STRUCT.Speed |= (MX_TEMP_OSPEEDR >> (MX_ADC_PIN_X << 1)) & 0x03;
		MX_GPIO_INIT_STRUCT.Pull = (MX_TEMP_PUPDR >> (MX_ADC_PIN_X << 1)) & 0x03;

		if(MX_ADC_PIN_X > 0x07)
		{
			MX_ADC_PIN_X -= 7;
			MX_GPIO_INIT_STRUCT.Alternate = (MX_TEMP_AFRH >> (MX_ADC_PIN_X << 2)) & 0x0f;
		} else {
			MX_GPIO_INIT_STRUCT.Alternate = (MX_TEMP_AFRL >> (MX_ADC_PIN_X << 2)) & 0x0f;
		}

		HAL_GPIO_Init(MX_ADC_PORT_X, &MX_GPIO_INIT_STRUCT);
	}

	#ifdef MX_ADC_TOUCH

	#warning "ADC Touch not yet supported on this device"

	#endif // MX_ADC_TOUCH


#elif defined MX_ADC_TYPE_4
/*******************************************************************************************
* ADC Type 4 Supported Devices  STM32F1
*******************************************************************************************/
	CALFUNCTION(void, FC_CAL_ADC_Enable_, (MX_UINT8 Channel, MX_UINT8 Conv_Speed, MX_UINT8 Vref, MX_UINT8 T_Charge))
	{
		switch (Channel)
		{
			case 0:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 0; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_0; break;
			case 1:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 1; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_1; break;
			case 2:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 2; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_2; break;
			case 3:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 3; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_3; break;
			case 4:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 4; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_4; break;
			case 5:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 5; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_5; break;
			case 6:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 6; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_6; break;
			case 7:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 7; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_7; break;
			case 8:  MX_ADC_PORT_X = GPIOB; MX_ADC_PIN_X = 0; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_8; break;
			case 9:  MX_ADC_PORT_X = GPIOB; MX_ADC_PIN_X = 1; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_9; break;
			case 10: MX_ADC_PORT_X = GPIOC; MX_ADC_PIN_X = 0; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_10; break;
			case 11: MX_ADC_PORT_X = GPIOC; MX_ADC_PIN_X = 1; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_11; break;
			case 12: MX_ADC_PORT_X = GPIOC; MX_ADC_PIN_X = 2; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_12; break;
			case 13: MX_ADC_PORT_X = GPIOC; MX_ADC_PIN_X = 3; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_13; break;
			case 14: MX_ADC_PORT_X = GPIOC; MX_ADC_PIN_X = 4; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_14; break;
			case 15: MX_ADC_PORT_X = GPIOC; MX_ADC_PIN_X = 5; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_15; break;
		}

		/*##-1- Configure the ADC peripheral #######################################*/

		#if (MX_ADC_NUM == 1)
			__HAL_RCC_ADC1_CLK_ENABLE();
			MX_ADC_HANDLE.Instance = ADC1;
		#endif

		#if (MX_ADC_NUM == 2)
			__HAL_RCC_ADC2_CLK_ENABLE();
			MX_ADC_HANDLE.Instance = ADC2;
		#endif

		#if (MX_ADC_NUM == 3)
			__HAL_RCC_ADC3_CLK_ENABLE();
			MX_ADC_HANDLE.Instance = ADC3;
		#endif

		// MX_ADC_HANDLE.Init.ClockPrescaler = ADC_CLOCKPRESCALER_PCLK_DIV4;	// ?
		// MX_ADC_HANDLE.Init.Resolution = ADC_RESOLUTION_12B;
		MX_ADC_HANDLE.Init.ScanConvMode = DISABLE;
		MX_ADC_HANDLE.Init.ContinuousConvMode = DISABLE;
		MX_ADC_HANDLE.Init.DiscontinuousConvMode = DISABLE;
		// MX_ADC_HANDLE.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_RISING;
		MX_ADC_HANDLE.Init.ExternalTrigConv = ADC_SOFTWARE_START;
		MX_ADC_HANDLE.Init.DataAlign = ADC_DATAALIGN_RIGHT;
		// MX_ADC_HANDLE.Init.DMAContinuousRequests = DISABLE;
		// MX_ADC_HANDLE.Init.EOCSelection = ENABLE;
		// MX_ADC_HANDLE.Init.LowPowerAutoWait = DISABLE;
		// MX_ADC_HANDLE.Init.LowPowerAutoPowerOff = DISABLE;
		// MX_ADC_HANDLE.Init.Overrun = ADC_OVR_DATA_PRESERVED;			// ?

		/*##-2- Configure ADC regular channel ######################################*/
		MX_ADC_CH_CONF.Rank = 1;	// ADC_RANK_CHANNEL_NUMBER;

		if (T_Charge > 71)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_239CYCLES_5;
		else if (T_Charge > 55)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_71CYCLES_5;
		else if (T_Charge > 41)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_55CYCLES_5;
		else if (T_Charge > 28)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_41CYCLES_5;
		else if (T_Charge > 13)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_28CYCLES_5;
		else if (T_Charge > 7)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_13CYCLES_5;
		else if (T_Charge > 1)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_7CYCLES_5;
		else
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;

  		// ##-2- Save current GPIO ##########################################
		/*******************************************
		MX_TEMP_MODER = MX_ADC_PORT_X->MODER;
		MX_TEMP_OTYPER = MX_ADC_PORT_X->OTYPER;
		MX_TEMP_OSPEEDR = MX_ADC_PORT_X->OSPEEDR;
		MX_TEMP_PUPDR = MX_ADC_PORT_X->PUPDR;
		MX_TEMP_AFRH = MX_ADC_PORT_X->AFR[0];
		MX_TEMP_AFRL = MX_ADC_PORT_X->AFR[1];
		*******************************************/

		// ##-2- Configure peripheral GPIO ##########################################
		MX_GPIO_INIT_STRUCT.Pin = 1 << MX_ADC_PIN_X;
		MX_GPIO_INIT_STRUCT.Mode = GPIO_MODE_ANALOG;
		MX_GPIO_INIT_STRUCT.Pull = GPIO_NOPULL;
		HAL_GPIO_Init(MX_ADC_PORT_X, &MX_GPIO_INIT_STRUCT);

		HAL_ADC_Init(&MX_ADC_HANDLE);
	}


	CALFUNCTION(MX_UINT16, FC_CAL_ADC_Sample_, (MX_UINT8 Sample_Mode))
	{
		MX_UINT16 iRetVal = 0;

		if (HAL_ADC_ConfigChannel(&MX_ADC_HANDLE, &MX_ADC_CH_CONF) == HAL_OK)
		{
			if (HAL_ADC_Start(&MX_ADC_HANDLE) == HAL_OK)
			{
				if (HAL_ADC_PollForConversion(&MX_ADC_HANDLE, 100) == HAL_OK)
				{
					iRetVal = HAL_ADC_GetValue(&MX_ADC_HANDLE);
					if(!Sample_Mode)
						iRetVal >>= 4;
				}
			}
		}
		return (iRetVal);
	}

	CALFUNCTION(void, FC_CAL_ADC_Disable_, ())
	{
		/*******************************************
		MX_GPIO_INIT_STRUCT.Pin = 1 << MX_ADC_PIN_X;
		MX_GPIO_INIT_STRUCT.Mode = (MX_TEMP_MODER >> (MX_ADC_PIN_X << 1)) & 0x03;
		MX_GPIO_INIT_STRUCT.Mode |= (((MX_TEMP_OTYPER >> MX_ADC_PIN_X) & 0x01) << 2);
		MX_GPIO_INIT_STRUCT.Speed |= (MX_TEMP_OSPEEDR >> (MX_ADC_PIN_X << 1)) & 0x03;
		MX_GPIO_INIT_STRUCT.Pull = (MX_TEMP_PUPDR >> (MX_ADC_PIN_X << 1)) & 0x03;

		if(MX_ADC_PIN_X > 0x07)
		{
			MX_ADC_PIN_X -= 7;
			MX_GPIO_INIT_STRUCT.Alternate = (MX_TEMP_AFRH >> (MX_ADC_PIN_X << 2)) & 0x0f;
		} else {
			MX_GPIO_INIT_STRUCT.Alternate = (MX_TEMP_AFRL >> (MX_ADC_PIN_X << 2)) & 0x0f;
		}

		HAL_GPIO_Init(MX_ADC_PORT_X, &MX_GPIO_INIT_STRUCT);
		*******************************************/
	}

	#ifdef MX_ADC_TOUCH

	#warning "ADC Touch not yet supported on this device"

	#endif // MX_ADC_TOUCH

#elif defined MX_ADC_TYPE_5
/*******************************************************************************************
* ADC Type 5 Supported Devices  STM32F7
*******************************************************************************************/
	CALFUNCTION(void, FC_CAL_ADC_Enable_, (MX_UINT8 Channel, MX_UINT8 Conv_Speed, MX_UINT8 Vref, MX_UINT8 T_Charge))
	{
		switch (Channel)
		{
			case 0:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 0; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_0; break;
			case 1:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 1; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_1; break;
			case 2:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 2; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_2; break;
			case 3:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 3; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_3; break;
			case 4:  MX_ADC_PORT_X = GPIOF; MX_ADC_PIN_X = 6; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_4; break;
			case 5:  MX_ADC_PORT_X = GPIOF; MX_ADC_PIN_X = 7; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_5; break;
			case 6:  MX_ADC_PORT_X = GPIOF; MX_ADC_PIN_X = 8; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_6; break;
			case 7:  MX_ADC_PORT_X = GPIOF; MX_ADC_PIN_X = 9; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_7; break;
			case 8:  MX_ADC_PORT_X = GPIOF; MX_ADC_PIN_X = 10; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_8; break;
			case 9:  MX_ADC_PORT_X = GPIOF; MX_ADC_PIN_X = 3; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_9; break;
			case 10: MX_ADC_PORT_X = GPIOC; MX_ADC_PIN_X = 0; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_10; break;
			case 11: MX_ADC_PORT_X = GPIOC; MX_ADC_PIN_X = 1; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_11; break;
			case 12: MX_ADC_PORT_X = GPIOC; MX_ADC_PIN_X = 2; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_12; break;
			case 13: MX_ADC_PORT_X = GPIOC; MX_ADC_PIN_X = 3; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_12; break;
			case 14: MX_ADC_PORT_X = GPIOF; MX_ADC_PIN_X = 4; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_14; break;
			case 15: MX_ADC_PORT_X = GPIOF; MX_ADC_PIN_X = 5; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_15; break;
		}

		/*##-1- Configure the ADC peripheral #######################################*/

		#if (MX_ADC_NUM == 1)
			__HAL_RCC_ADC1_CLK_ENABLE();
			MX_ADC_HANDLE.Instance = ADC1;
		#endif

		#if (MX_ADC_NUM == 2)
			__HAL_RCC_ADC2_CLK_ENABLE();
			MX_ADC_HANDLE.Instance = ADC2;
		#endif

		#if (MX_ADC_NUM == 3)
			__HAL_RCC_ADC3_CLK_ENABLE();
			MX_ADC_HANDLE.Instance = ADC3;
		#endif

		if (Conv_Speed == 2)
			MX_ADC_HANDLE.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV2;
		else if (Conv_Speed == 4)
			MX_ADC_HANDLE.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;
		else if (Conv_Speed == 6)
			MX_ADC_HANDLE.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV6;
		else
			MX_ADC_HANDLE.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV8;

		MX_ADC_HANDLE.Init.Resolution = ADC_RESOLUTION_12B;
		MX_ADC_HANDLE.Init.ScanConvMode = DISABLE;
		MX_ADC_HANDLE.Init.ContinuousConvMode = DISABLE;
		MX_ADC_HANDLE.Init.DiscontinuousConvMode = DISABLE;
		MX_ADC_HANDLE.Init.NbrOfDiscConversion = 0;
		MX_ADC_HANDLE.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_RISING;
		MX_ADC_HANDLE.Init.ExternalTrigConv = ADC_SOFTWARE_START;
		MX_ADC_HANDLE.Init.DataAlign = ADC_DATAALIGN_RIGHT;
		MX_ADC_HANDLE.Init.NbrOfConversion = 1;
		MX_ADC_HANDLE.Init.DMAContinuousRequests = DISABLE;
		MX_ADC_HANDLE.Init.EOCSelection = ENABLE;

		/*##-2- Configure ADC regular channel ######################################*/
		MX_ADC_CH_CONF.Rank = 1;
		MX_ADC_CH_CONF.Offset = 0;
		if (T_Charge > 144)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_480CYCLES;
		else if (T_Charge > 112)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_144CYCLES;
		else if (T_Charge > 84)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_112CYCLES;
		else if (T_Charge > 56)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_84CYCLES;
		else if (T_Charge > 28)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_56CYCLES;
		else if (T_Charge > 15)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_28CYCLES;
		else if (T_Charge > 3)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_15CYCLES;
		else
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_3CYCLES;

		// ##-2- Save current GPIO ##########################################
		MX_TEMP_MODER = MX_ADC_PORT_X->MODER;
		MX_TEMP_OTYPER = MX_ADC_PORT_X->OTYPER;
		MX_TEMP_OSPEEDR = MX_ADC_PORT_X->OSPEEDR;
		MX_TEMP_PUPDR = MX_ADC_PORT_X->PUPDR;
		MX_TEMP_AFRH = MX_ADC_PORT_X->AFR[0];
		MX_TEMP_AFRL = MX_ADC_PORT_X->AFR[1];

		// ##-2- Configure peripheral GPIO ##########################################
		MX_GPIO_INIT_STRUCT.Pin = 1 << MX_ADC_PIN_X;
		MX_GPIO_INIT_STRUCT.Mode = GPIO_MODE_ANALOG;
		MX_GPIO_INIT_STRUCT.Pull = GPIO_NOPULL;
		HAL_GPIO_Init(MX_ADC_PORT_X, &MX_GPIO_INIT_STRUCT);

		HAL_ADC_Init(&MX_ADC_HANDLE);
	}


	CALFUNCTION(MX_UINT16, FC_CAL_ADC_Sample_, (MX_UINT8 Sample_Mode))
	{
		MX_UINT16 iRetVal = 0;

		if (HAL_ADC_ConfigChannel(&MX_ADC_HANDLE, &MX_ADC_CH_CONF) == HAL_OK)
		{
			if (HAL_ADC_Start(&MX_ADC_HANDLE) == HAL_OK)
			{
				if (HAL_ADC_PollForConversion(&MX_ADC_HANDLE, 100) == HAL_OK)
				{
					iRetVal = HAL_ADC_GetValue(&MX_ADC_HANDLE);
					if(!Sample_Mode)
						iRetVal >>= 4;
				}
			}
		}
		return (iRetVal);
	}

	CALFUNCTION(void, FC_CAL_ADC_Disable_, ())
	{

		MX_GPIO_INIT_STRUCT.Pin = 1 << MX_ADC_PIN_X;
		MX_GPIO_INIT_STRUCT.Mode = (MX_TEMP_MODER >> (MX_ADC_PIN_X << 1)) & 0x03;
		MX_GPIO_INIT_STRUCT.Mode |= (((MX_TEMP_OTYPER >> MX_ADC_PIN_X) & 0x01) << 2);
		MX_GPIO_INIT_STRUCT.Speed |= (MX_TEMP_OSPEEDR >> (MX_ADC_PIN_X << 1)) & 0x03;
		MX_GPIO_INIT_STRUCT.Pull = (MX_TEMP_PUPDR >> (MX_ADC_PIN_X << 1)) & 0x03;

		if(MX_ADC_PIN_X > 0x07)
		{
			MX_ADC_PIN_X -= 7;
			MX_GPIO_INIT_STRUCT.Alternate = (MX_TEMP_AFRH >> (MX_ADC_PIN_X << 2)) & 0x0f;
		} else {
			MX_GPIO_INIT_STRUCT.Alternate = (MX_TEMP_AFRL >> (MX_ADC_PIN_X << 2)) & 0x0f;
		}

		HAL_GPIO_Init(MX_ADC_PORT_X, &MX_GPIO_INIT_STRUCT);
	}

	#ifdef MX_ADC_TOUCH

	#warning "ADC Touch not yet supported on this device"

	#endif // MX_ADC_TOUCH

#elif defined MX_ADC_TYPE_6
/*******************************************************************************************
* ADC Type 6 Supported Devices  STM32H742/743/745/747/750/753/755/757
*
* Channel = ADC1 input number (INPn), so the device file adc='n' is the datasheet channel:
*   0 PA0_C  1 PA1_C  2 PF11  3 PA6  4 PC4  5 PB1  6 PF12  7 PA7  8 PC5  9 PB0
*  10 PC0   11 PC1   12 PC2  13 PC3 14 PA2 15 PA3 16 PA0  17 PA1 18 PA4 19 PA5
*  20 PC2_C (ADC3 INP0)  21 PC3_C (ADC3 INP1)  22 PF13 (ADC2 INP2)  23 PF3 (ADC3 INP5)
* The _C pads are analogue only: no GPIO set up, and their analogue switch is opened so
* they are not joined to the PA0/PA1/PC2/PC3 pins.
* ADC kernel clock = per_ck (HSI 64MHz) / Conv_Speed (2 minimum). 12-bit results.
* T_Charge is the acquisition time in microseconds.
*******************************************************************************************/
	#ifndef MX_ADC_H7_GLOBALS
	#define MX_ADC_H7_GLOBALS
		MX_UINT8 MX_ADC_H7_CAL = 0;		// bit 0 = ADC1 calibrated, bit 1 = ADC3 calibrated, bit 2 = ADC2 calibrated
	#endif

	CALFUNCTION(void, FC_CAL_ADC_Enable_, (MX_UINT8 Channel, MX_UINT8 Conv_Speed, MX_UINT8 Vref, MX_UINT8 T_Charge))
	{
		RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};
		MX_UINT32 cycles;
		MX_UINT8 calbit;

		MX_ADC_HANDLE.Instance = ADC1;
		MX_ADC_PORT_X = 0;
		MX_ADC_PIN_X = 0;
		__HAL_RCC_SYSCFG_CLK_ENABLE();

		switch (Channel)
		{
			case 0:  MX_ADC_CH_CONF.Channel = ADC_CHANNEL_0;
					 HAL_SYSCFG_AnalogSwitchConfig(SYSCFG_SWITCH_PA0, SYSCFG_SWITCH_PA0_OPEN); break;
			case 1:  MX_ADC_CH_CONF.Channel = ADC_CHANNEL_1;
					 HAL_SYSCFG_AnalogSwitchConfig(SYSCFG_SWITCH_PA1, SYSCFG_SWITCH_PA1_OPEN); break;
			case 2:  MX_ADC_PORT_X = GPIOF; MX_ADC_PIN_X = 11; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_2; break;
			case 3:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 6;  MX_ADC_CH_CONF.Channel = ADC_CHANNEL_3; break;
			case 4:  MX_ADC_PORT_X = GPIOC; MX_ADC_PIN_X = 4;  MX_ADC_CH_CONF.Channel = ADC_CHANNEL_4; break;
			case 5:  MX_ADC_PORT_X = GPIOB; MX_ADC_PIN_X = 1;  MX_ADC_CH_CONF.Channel = ADC_CHANNEL_5; break;
			case 6:  MX_ADC_PORT_X = GPIOF; MX_ADC_PIN_X = 12; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_6; break;
			case 7:  MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 7;  MX_ADC_CH_CONF.Channel = ADC_CHANNEL_7; break;
			case 8:  MX_ADC_PORT_X = GPIOC; MX_ADC_PIN_X = 5;  MX_ADC_CH_CONF.Channel = ADC_CHANNEL_8; break;
			case 9:  MX_ADC_PORT_X = GPIOB; MX_ADC_PIN_X = 0;  MX_ADC_CH_CONF.Channel = ADC_CHANNEL_9; break;
			case 10: MX_ADC_PORT_X = GPIOC; MX_ADC_PIN_X = 0;  MX_ADC_CH_CONF.Channel = ADC_CHANNEL_10; break;
			case 11: MX_ADC_PORT_X = GPIOC; MX_ADC_PIN_X = 1;  MX_ADC_CH_CONF.Channel = ADC_CHANNEL_11; break;
			case 12: MX_ADC_PORT_X = GPIOC; MX_ADC_PIN_X = 2;  MX_ADC_CH_CONF.Channel = ADC_CHANNEL_12; break;
			case 13: MX_ADC_PORT_X = GPIOC; MX_ADC_PIN_X = 3;  MX_ADC_CH_CONF.Channel = ADC_CHANNEL_13; break;
			case 14: MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 2;  MX_ADC_CH_CONF.Channel = ADC_CHANNEL_14; break;
			case 15: MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 3;  MX_ADC_CH_CONF.Channel = ADC_CHANNEL_15; break;
			case 16: MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 0;  MX_ADC_CH_CONF.Channel = ADC_CHANNEL_16; break;
			case 17: MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 1;  MX_ADC_CH_CONF.Channel = ADC_CHANNEL_17; break;
			case 18: MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 4;  MX_ADC_CH_CONF.Channel = ADC_CHANNEL_18; break;
			case 19: MX_ADC_PORT_X = GPIOA; MX_ADC_PIN_X = 5;  MX_ADC_CH_CONF.Channel = ADC_CHANNEL_19; break;
			case 20: MX_ADC_HANDLE.Instance = ADC3; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_0;
					 HAL_SYSCFG_AnalogSwitchConfig(SYSCFG_SWITCH_PC2, SYSCFG_SWITCH_PC2_OPEN); break;
			case 21: MX_ADC_HANDLE.Instance = ADC3; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_1;
					 HAL_SYSCFG_AnalogSwitchConfig(SYSCFG_SWITCH_PC3, SYSCFG_SWITCH_PC3_OPEN); break;
			case 22: MX_ADC_HANDLE.Instance = ADC2; MX_ADC_PORT_X = GPIOF; MX_ADC_PIN_X = 13; MX_ADC_CH_CONF.Channel = ADC_CHANNEL_2; break;
			case 23: MX_ADC_HANDLE.Instance = ADC3; MX_ADC_PORT_X = GPIOF; MX_ADC_PIN_X = 3;  MX_ADC_CH_CONF.Channel = ADC_CHANNEL_5; break;
			default: MX_ADC_CH_CONF.Channel = ADC_CHANNEL_0; break;
		}

		/* ADC kernel clock from per_ck (HSI 64MHz after reset) */
		PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_ADC;
		PeriphClkInit.AdcClockSelection = RCC_ADCCLKSOURCE_CLKP;
		HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit);

		if (MX_ADC_HANDLE.Instance == ADC3)
		{
			__HAL_RCC_ADC3_CLK_ENABLE();
			calbit = 2;
		}
		else
		{
			__HAL_RCC_ADC12_CLK_ENABLE();
			calbit = (MX_ADC_HANDLE.Instance == ADC2) ? 4 : 1;
		}

		if (Conv_Speed <= 2)
			MX_ADC_HANDLE.Init.ClockPrescaler = ADC_CLOCK_ASYNC_DIV2;
		else if (Conv_Speed <= 4)
			MX_ADC_HANDLE.Init.ClockPrescaler = ADC_CLOCK_ASYNC_DIV4;
		else if (Conv_Speed <= 8)
			MX_ADC_HANDLE.Init.ClockPrescaler = ADC_CLOCK_ASYNC_DIV8;
		else if (Conv_Speed <= 16)
			MX_ADC_HANDLE.Init.ClockPrescaler = ADC_CLOCK_ASYNC_DIV16;
		else if (Conv_Speed <= 32)
			MX_ADC_HANDLE.Init.ClockPrescaler = ADC_CLOCK_ASYNC_DIV32;
		else if (Conv_Speed <= 64)
			MX_ADC_HANDLE.Init.ClockPrescaler = ADC_CLOCK_ASYNC_DIV64;
		else if (Conv_Speed <= 128)
			MX_ADC_HANDLE.Init.ClockPrescaler = ADC_CLOCK_ASYNC_DIV128;
		else
			MX_ADC_HANDLE.Init.ClockPrescaler = ADC_CLOCK_ASYNC_DIV256;

		MX_ADC_HANDLE.Init.Resolution = ADC_RESOLUTION_12B;
		MX_ADC_HANDLE.Init.ScanConvMode = ADC_SCAN_DISABLE;
		MX_ADC_HANDLE.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
		MX_ADC_HANDLE.Init.LowPowerAutoWait = DISABLE;
		MX_ADC_HANDLE.Init.ContinuousConvMode = DISABLE;
		MX_ADC_HANDLE.Init.NbrOfConversion = 1;
		MX_ADC_HANDLE.Init.DiscontinuousConvMode = DISABLE;
		MX_ADC_HANDLE.Init.ExternalTrigConv = ADC_SOFTWARE_START;
		MX_ADC_HANDLE.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
		MX_ADC_HANDLE.Init.ConversionDataManagement = ADC_CONVERSIONDATA_DR;
		MX_ADC_HANDLE.Init.Overrun = ADC_OVR_DATA_OVERWRITTEN;
		MX_ADC_HANDLE.Init.LeftBitShift = ADC_LEFTBITSHIFT_NONE;
		MX_ADC_HANDLE.Init.OversamplingMode = DISABLE;

		/* Acquisition time: T_Charge us at the ~16MHz effective ADC clock */
		cycles = (MX_UINT32)T_Charge * 16;
		MX_ADC_CH_CONF.Rank = ADC_REGULAR_RANK_1;
		MX_ADC_CH_CONF.SingleDiff = ADC_SINGLE_ENDED;
		MX_ADC_CH_CONF.OffsetNumber = ADC_OFFSET_NONE;
		MX_ADC_CH_CONF.Offset = 0;
		if (cycles > 387)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_810CYCLES_5;
		else if (cycles > 64)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_387CYCLES_5;
		else if (cycles > 32)
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_64CYCLES_5;
		else
			MX_ADC_CH_CONF.SamplingTime = ADC_SAMPLETIME_32CYCLES_5;

		/* Pin to analogue, remembering its mode and pulls for Disable */
		if (MX_ADC_PORT_X)
		{
			MX_TEMP_MODER = MX_ADC_PORT_X->MODER;
			MX_TEMP_PUPDR = MX_ADC_PORT_X->PUPDR;
			MX_GPIO_INIT_STRUCT.Pin = 1 << MX_ADC_PIN_X;
			MX_GPIO_INIT_STRUCT.Mode = GPIO_MODE_ANALOG;
			MX_GPIO_INIT_STRUCT.Pull = GPIO_NOPULL;
			MX_GPIO_INIT_STRUCT.Speed = GPIO_SPEED_FREQ_LOW;
			HAL_GPIO_Init(MX_ADC_PORT_X, &MX_GPIO_INIT_STRUCT);
		}

		if (HAL_ADC_Init(&MX_ADC_HANDLE) == HAL_OK)
		{
			/* Calibrate each ADC once (it keeps the result until it is powered down) */
			if ((MX_ADC_H7_CAL & calbit) == 0)
			{
				if (HAL_ADCEx_Calibration_Start(&MX_ADC_HANDLE, ADC_CALIB_OFFSET_LINEARITY, ADC_SINGLE_ENDED) == HAL_OK)
					MX_ADC_H7_CAL |= calbit;
			}
		}
	}


	CALFUNCTION(MX_UINT16, FC_CAL_ADC_Sample_, (MX_UINT8 Sample_Mode))
	{
		MX_UINT16 iRetVal = 0;

		if (HAL_ADC_ConfigChannel(&MX_ADC_HANDLE, &MX_ADC_CH_CONF) == HAL_OK)
		{
			if (HAL_ADC_Start(&MX_ADC_HANDLE) == HAL_OK)
			{
				if (HAL_ADC_PollForConversion(&MX_ADC_HANDLE, 100) == HAL_OK)
				{
					iRetVal = HAL_ADC_GetValue(&MX_ADC_HANDLE);
					if (!Sample_Mode)
						iRetVal >>= 4;
				}
				HAL_ADC_Stop(&MX_ADC_HANDLE);
			}
		}
		return (iRetVal);
	}

	CALFUNCTION(void, FC_CAL_ADC_Disable_, ())
	{
		MX_UINT32 m2;

		if (MX_ADC_PORT_X)
		{
			/* Put back the pin's mode and pull-up/down as they were before Enable */
			m2 = 3UL << (MX_ADC_PIN_X * 2);
			MX_ADC_PORT_X->PUPDR = (MX_ADC_PORT_X->PUPDR & ~m2) | (MX_TEMP_PUPDR & m2);
			MX_ADC_PORT_X->MODER = (MX_ADC_PORT_X->MODER & ~m2) | (MX_TEMP_MODER & m2);
		}
	}

	#ifdef MX_ADC_TOUCH

	#warning "ADC Touch not yet supported on this device"

	#endif // MX_ADC_TOUCH
#endif



