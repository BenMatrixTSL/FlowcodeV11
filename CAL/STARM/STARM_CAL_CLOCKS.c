// CRC: 675B15CA0DE03A7497A65F03351863B93D8DFBB3B6960DACF67DB601F837E3BE51709219B24776899D8775E8924234175E2BB879229DC221599C110569B5B7A909E276128AF11B6F56996EC7634A95AFD40765EF942CB299A9B11F738DF98E155BCFEF6C76FF7798A2E3A454CEFD5F3A12EEC636DE5FCE0BEEAF9382F2FBFF4B67605F30B58C3C408F0CCF2D08C2F18EDEF40CC200B06FCE979C8F4B338862BC240E5F36F4B2BFB95718654573363A600C6F71DB1518FDEB549D34A0D5AD11F31DE60CBFABE06B0DCF09A4D287C28A13DFC7208DCD478CE9D2AD5B899D5932CF499F10447F50333B
// REVISION: 5.0
// GUID: 01370F46-1953-4638-AF61-8D96F35B9284
// DATE: 10\12\2026
// DIR: CAL\STARM\STARM_CAL_CLOCKS.c
/*********************************************************************
 *                  Flowcode CAL CLOCKS File
 *
 * File: STARM_CAL_CLOCKS.c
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
 * 121016 | LM | Created
 * 071226 | -- | STM32H7 clock setup (own SystemClocksSetup, derives PLL ranges, VOS and flash latency)

 *
 */

#if RCC_AHB_PRE < 2
	#define RCC_AHB_PRE_DIVX RCC_SYSCLK_DIV1
#elif RCC_AHB_PRE < 4
	#define RCC_AHB_PRE_DIVX RCC_SYSCLK_DIV2
#elif RCC_AHB_PRE < 8
	#define RCC_AHB_PRE_DIVX RCC_SYSCLK_DIV4
#elif RCC_AHB_PRE < 16
	#define RCC_AHB_PRE_DIVX RCC_SYSCLK_DIV8
#elif RCC_AHB_PRE < 32
	#define RCC_AHB_PRE_DIVX RCC_SYSCLK_DIV16
#elif RCC_AHB_PRE < 64
	#define RCC_AHB_PRE_DIVX RCC_SYSCLK_DIV32
#elif RCC_AHB_PRE < 128
	#define RCC_AHB_PRE_DIVX RCC_SYSCLK_DIV64
#elif RCC_AHB_PRE < 256
	#define RCC_AHB_PRE_DIVX RCC_SYSCLK_DIV128
#elif RCC_AHB_PRE < 512
	#define RCC_AHB_PRE_DIVX RCC_SYSCLK_DIV256
#else
	#define RCC_AHB_PRE_DIVX RCC_SYSCLK_DIV512
#endif

#if RCC_APB1_PRE < 2
	#define RCC_APB1_PRE_DIVX RCC_HCLK_DIV1
#elif RCC_APB1_PRE < 4
	#define RCC_APB1_PRE_DIVX RCC_HCLK_DIV2
#elif RCC_APB1_PRE < 8
	#define RCC_APB1_PRE_DIVX RCC_HCLK_DIV4
#elif RCC_APB1_PRE < 16
	#define RCC_APB1_PRE_DIVX RCC_HCLK_DIV8
#else
	#define RCC_APB1_PRE_DIVX RCC_HCLK_DIV16
#endif

#if RCC_APB2_PRE < 2
	#define RCC_APB2_PRE_DIVX RCC_HCLK_DIV1
#elif RCC_APB2_PRE < 4
	#define RCC_APB2_PRE_DIVX RCC_HCLK_DIV2
#elif RCC_APB2_PRE < 8
	#define RCC_APB2_PRE_DIVX RCC_HCLK_DIV4
#elif RCC_APB2_PRE < 16
	#define RCC_APB2_PRE_DIVX RCC_HCLK_DIV8
#else
	#define RCC_APB2_PRE_DIVX RCC_HCLK_DIV16
#endif

#if defined(RCC_PLL_MUL)
#if RCC_PLL_MUL > 15
	#define RCC_PLL_MULX RCC_PLL_MUL16
#elif RCC_PLL_MUL > 14
	#define RCC_PLL_MULX RCC_PLL_MUL15
#elif RCC_PLL_MUL > 13
	#define RCC_PLL_MULX RCC_PLL_MUL14
#elif RCC_PLL_MUL > 12
	#define RCC_PLL_MULX RCC_PLL_MUL13
#elif RCC_PLL_MUL > 11
	#define RCC_PLL_MULX RCC_PLL_MUL12
#elif RCC_PLL_MUL > 10
	#define RCC_PLL_MULX RCC_PLL_MUL11
#elif RCC_PLL_MUL > 9
	#define RCC_PLL_MULX RCC_PLL_MUL10
#elif RCC_PLL_MUL > 8
	#define RCC_PLL_MULX RCC_PLL_MUL9
#elif RCC_PLL_MUL > 7
	#define RCC_PLL_MULX RCC_PLL_MUL8
#elif RCC_PLL_MUL > 6
	#define RCC_PLL_MULX RCC_PLL_MUL7
#elif RCC_PLL_MUL > 5
	#define RCC_PLL_MULX RCC_PLL_MUL6
#elif RCC_PLL_MUL > 4
	#define RCC_PLL_MULX RCC_PLL_MUL5
#elif RCC_PLL_MUL > 3
	#define RCC_PLL_MULX RCC_PLL_MUL4
#elif RCC_PLL_MUL > 2
	#define RCC_PLL_MULX RCC_PLL_MUL3
#else
	#define RCC_PLL_MULX RCC_PLL_MUL2
#endif
#endif

#if defined(RCC_PRE_DIV)
	#if RCC_PRE_DIV > 15
		#define RCC_PRE_DIVX RCC_PREDIV_DIV16
	#elif RCC_PRE_DIV > 14
		#define RCC_PRE_DIVX RCC_PREDIV_DIV15
	#elif RCC_PRE_DIV > 13
		#define RCC_PRE_DIVX RCC_PREDIV_DIV14
	#elif RCC_PRE_DIV > 12
		#define RCC_PRE_DIVX RCC_PREDIV_DIV13
	#elif RCC_PRE_DIV > 11
		#define RCC_PRE_DIVX RCC_PREDIV_DIV12
	#elif RCC_PRE_DIV > 10
		#define RCC_PRE_DIVX RCC_PREDIV_DIV11
	#elif RCC_PRE_DIV > 9
		#define RCC_PRE_DIVX RCC_PREDIV_DIV10
	#elif RCC_PRE_DIV > 8
		#define RCC_PRE_DIVX RCC_PREDIV_DIV9
	#elif RCC_PRE_DIV > 7
		#define RCC_PRE_DIVX RCC_PREDIV_DIV8
	#elif RCC_PRE_DIV > 6
		#define RCC_PRE_DIVX RCC_PREDIV_DIV7
	#elif RCC_PRE_DIV > 5
		#define RCC_PRE_DIVX RCC_PREDIV_DIV6
	#elif RCC_PRE_DIV > 4
		#define RCC_PRE_DIVX RCC_PREDIV_DIV5
	#elif RCC_PRE_DIV > 3
		#define RCC_PRE_DIVX RCC_PREDIV_DIV4
	#elif RCC_PRE_DIV > 2
		#define RCC_PRE_DIVX RCC_PREDIV_DIV3
	#elif RCC_PRE_DIV > 1
		#define RCC_PRE_DIVX RCC_PREDIV_DIV2
	#else
		#define RCC_PRE_DIVX RCC_PREDIV_DIV1
	#endif
#elif defined(RCC_HSE_DIV)
	#if RCC_HSE_DIV > 15
		#define RCC_PRE_DIVX RCC_HSE_PREDIV_DIV16
	#elif RCC_HSE_DIV > 14
		#define RCC_PRE_DIVX RCC_HSE_PREDIV_DIV15
	#elif RCC_HSE_DIV > 13
		#define RCC_PRE_DIVX RCC_HSE_PREDIV_DIV14
	#elif RCC_HSE_DIV > 12
		#define RCC_PRE_DIVX RCC_HSE_PREDIV_DIV13
	#elif RCC_HSE_DIV > 11
		#define RCC_PRE_DIVX RCC_HSE_PREDIV_DIV12
	#elif RCC_HSE_DIV > 10
		#define RCC_PRE_DIVX RCC_HSE_PREDIV_DIV11
	#elif RCC_HSE_DIV > 9
		#define RCC_PRE_DIVX RCC_HSE_PREDIV_DIV10
	#elif RCC_HSE_DIV > 8
		#define RCC_PRE_DIVX RCC_HSE_PREDIV_DIV9
	#elif RCC_HSE_DIV > 7
		#define RCC_PRE_DIVX RCC_HSE_PREDIV_DIV8
	#elif RCC_HSE_DIV > 6
		#define RCC_PRE_DIVX RCC_HSE_PREDIV_DIV7
	#elif RCC_HSE_DIV > 5
		#define RCC_PRE_DIVX RCC_HSE_PREDIV_DIV6
	#elif RCC_HSE_DIV > 4
		#define RCC_PRE_DIVX RCC_HSE_PREDIV_DIV5
	#elif RCC_HSE_DIV > 3
		#define RCC_PRE_DIVX RCC_HSE_PREDIV_DIV4
	#elif RCC_HSE_DIV > 2
		#define RCC_PRE_DIVX RCC_HSE_PREDIV_DIV3
	#elif RCC_HSE_DIV > 1
		#define RCC_PRE_DIVX RCC_HSE_PREDIV_DIV2
	#else
		#define RCC_PRE_DIVX RCC_HSE_PREDIV_DIV1
	#endif
#endif
	
#if   (FLASH_LTNC > 7) && (defined FLASH_LATENCY_8)
	#define FLASH_LATENCY_X FLASH_LATENCY_8
#elif (FLASH_LTNC > 6) && (defined FLASH_LATENCY_7)
	#define FLASH_LATENCY_X FLASH_LATENCY_7
#elif (FLASH_LTNC > 5) && (defined FLASH_LATENCY_6)
	#define FLASH_LATENCY_X FLASH_LATENCY_6
#elif (FLASH_LTNC > 4) && (defined FLASH_LATENCY_5)
	#define FLASH_LATENCY_X FLASH_LATENCY_5
#elif (FLASH_LTNC > 3) && (defined FLASH_LATENCY_4)
	#define FLASH_LATENCY_X FLASH_LATENCY_4
#elif (FLASH_LTNC > 2) && (defined FLASH_LATENCY_3)
	#define FLASH_LATENCY_X FLASH_LATENCY_3
#elif (FLASH_LTNC > 1) && (defined FLASH_LATENCY_2)
	#define FLASH_LATENCY_X FLASH_LATENCY_2
#elif (FLASH_LTNC > 0) && (defined FLASH_LATENCY_1)
	#define FLASH_LATENCY_X FLASH_LATENCY_1
#else
	#define FLASH_LATENCY_X FLASH_LATENCY_0
#endif
	
	
/**
  * @brief  This function handles SysTick Handler.
  * @param  None
  * @retval None
  */
void SysTick_Handler(void)
{
	HAL_IncTick();
	HAL_SYSTICK_IRQHandler();
}

void Error_Handler()
{
}

#if defined(STM32H7)
/*********************************************************************
 * STM32H7 clock setup
 *
 * Configuration (from the device file):
 *   RCC_OSC_TYPE    0 = HSI, 1 = HSE crystal, 3 = HSE bypass (external clock)
 *   RCC_PLL_SRC     0 = PLL off, 1 = HSI, 2 = HSE
 *   RCC_PLLM/N/P/Q/R  PLL1 dividers; Q clocks SPI1/2/3, so keep it near 100MHz
 *   RCC_SYSCLK_SRC  0 = HSI, 1 = HSE, 2 = PLL1 P
 *   RCC_SYS_PRE     D1CPRE  (CPU clock = SYSCLK / RCC_SYS_PRE), default 1
 *   RCC_AHB_PRE     HPRE    (AXI/AHB clock = CPU clock / RCC_AHB_PRE)
 *   RCC_APB1_PRE / RCC_APB2_PRE / RCC_APB3_PRE / RCC_APB4_PRE, APB3/4 default to APB1
 *   FLASH_LTNC      minimum flash wait states (raised automatically if too low)
 *   MX_PWR_SUPPLY   board power wiring, default PWR_LDO_SUPPLY (put in the device defines)
 *   MX_HSE_EN_PORT / MX_HSE_EN_PIN  optional GPIO driven high to power the HSE oscillator
 *
 * The PLL input and VCO ranges, the voltage scale (VOS0 above 400MHz CPU or 200MHz AXI,
 * otherwise VOS1) and the flash wait states are worked out from the above.
 * Anything a bootloader left running (PLL, interrupts, MPU, vector table) is reset first.
 *********************************************************************/

#ifndef MX_PWR_SUPPLY
	#define MX_PWR_SUPPLY		PWR_LDO_SUPPLY
#endif
#ifndef RCC_SYS_PRE
	#define RCC_SYS_PRE			1
#endif
#ifndef RCC_PLLQ
	#define RCC_PLLQ			8
#endif
#ifndef RCC_PLLR
	#define RCC_PLLR			8
#endif
#ifndef RCC_APB3_PRE
	#define RCC_APB3_PRE		RCC_APB1_PRE
#endif
#ifndef RCC_APB4_PRE
	#define RCC_APB4_PRE		RCC_APB1_PRE
#endif

#if (RCC_PLL_SRC == 2)
	#define MX_H7_PLL_IN		(HSE_VALUE)
#else
	#define MX_H7_PLL_IN		(HSI_VALUE)
#endif
#define MX_H7_VCI				(MX_H7_PLL_IN / RCC_PLLM)
#define MX_H7_VCO				(MX_H7_VCI * RCC_PLLN)

#if (RCC_SYSCLK_SRC == 2)
	#define MX_H7_SYSCLK		(MX_H7_VCO / RCC_PLLP)
#elif (RCC_SYSCLK_SRC == 1)
	#define MX_H7_SYSCLK		(HSE_VALUE)
#else
	#define MX_H7_SYSCLK		(HSI_VALUE)
#endif
#define MX_H7_CPUCLK			(MX_H7_SYSCLK / RCC_SYS_PRE)
#define MX_H7_AXICLK			(MX_H7_CPUCLK / RCC_AHB_PRE)

#if (MX_H7_VCI < 2000000)
	#define MX_H7_PLLRGE		RCC_PLL1VCIRANGE_0
#elif (MX_H7_VCI < 4000000)
	#define MX_H7_PLLRGE		RCC_PLL1VCIRANGE_1
#elif (MX_H7_VCI < 8000000)
	#define MX_H7_PLLRGE		RCC_PLL1VCIRANGE_2
#else
	#define MX_H7_PLLRGE		RCC_PLL1VCIRANGE_3
#endif
#if (MX_H7_VCI < 2000000)
	#define MX_H7_VCOSEL		RCC_PLL1VCOMEDIUM
#else
	#define MX_H7_VCOSEL		RCC_PLL1VCOWIDE
#endif

#if (MX_H7_CPUCLK > 400000000) || (MX_H7_AXICLK > 200000000)
	#define MX_H7_VOS			PWR_REGULATOR_VOLTAGE_SCALE0
#else
	#define MX_H7_VOS			PWR_REGULATOR_VOLTAGE_SCALE1
#endif

// Flash wait states for the AXI clock (RM0399 / RM0433, conservative)
#if (MX_H7_AXICLK <= 70000000)
	#define MX_H7_WS			0
#elif (MX_H7_AXICLK <= 140000000)
	#define MX_H7_WS			1
#elif (MX_H7_AXICLK <= 185000000)
	#define MX_H7_WS			2
#elif (MX_H7_AXICLK <= 210000000)
	#define MX_H7_WS			3
#else
	#define MX_H7_WS			4
#endif
#if (defined FLASH_LTNC) && (FLASH_LTNC > MX_H7_WS)
	#define MX_H7_LATENCY		FLASH_LATENCY_X
#elif (MX_H7_WS == 0)
	#define MX_H7_LATENCY		FLASH_LATENCY_0
#elif (MX_H7_WS == 1)
	#define MX_H7_LATENCY		FLASH_LATENCY_1
#elif (MX_H7_WS == 2)
	#define MX_H7_LATENCY		FLASH_LATENCY_2
#elif (MX_H7_WS == 3)
	#define MX_H7_LATENCY		FLASH_LATENCY_3
#else
	#define MX_H7_LATENCY		FLASH_LATENCY_4
#endif

#if (RCC_SYS_PRE < 2)
	#define MX_H7_D1CPRE		RCC_SYSCLK_DIV1
#elif (RCC_SYS_PRE < 4)
	#define MX_H7_D1CPRE		RCC_SYSCLK_DIV2
#elif (RCC_SYS_PRE < 8)
	#define MX_H7_D1CPRE		RCC_SYSCLK_DIV4
#elif (RCC_SYS_PRE < 16)
	#define MX_H7_D1CPRE		RCC_SYSCLK_DIV8
#elif (RCC_SYS_PRE < 64)
	#define MX_H7_D1CPRE		RCC_SYSCLK_DIV16
#elif (RCC_SYS_PRE < 128)
	#define MX_H7_D1CPRE		RCC_SYSCLK_DIV64
#elif (RCC_SYS_PRE < 256)
	#define MX_H7_D1CPRE		RCC_SYSCLK_DIV128
#elif (RCC_SYS_PRE < 512)
	#define MX_H7_D1CPRE		RCC_SYSCLK_DIV256
#else
	#define MX_H7_D1CPRE		RCC_SYSCLK_DIV512
#endif

#if (RCC_AHB_PRE < 2)
	#define MX_H7_HPRE			RCC_HCLK_DIV1
#elif (RCC_AHB_PRE < 4)
	#define MX_H7_HPRE			RCC_HCLK_DIV2
#elif (RCC_AHB_PRE < 8)
	#define MX_H7_HPRE			RCC_HCLK_DIV4
#elif (RCC_AHB_PRE < 16)
	#define MX_H7_HPRE			RCC_HCLK_DIV8
#elif (RCC_AHB_PRE < 64)
	#define MX_H7_HPRE			RCC_HCLK_DIV16
#elif (RCC_AHB_PRE < 128)
	#define MX_H7_HPRE			RCC_HCLK_DIV64
#elif (RCC_AHB_PRE < 256)
	#define MX_H7_HPRE			RCC_HCLK_DIV128
#elif (RCC_AHB_PRE < 512)
	#define MX_H7_HPRE			RCC_HCLK_DIV256
#else
	#define MX_H7_HPRE			RCC_HCLK_DIV512
#endif

#define MX_H7_APB_DIV(bus, pre)	((pre) < 2 ? RCC_##bus##_DIV1 : (pre) < 4 ? RCC_##bus##_DIV2 : (pre) < 8 ? RCC_##bus##_DIV4 : (pre) < 16 ? RCC_##bus##_DIV8 : RCC_##bus##_DIV16)

extern uint32_t g_pfnVectors[];		// vector table from the ST startup file

void SystemClocksSetup(void)
{
	RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
	RCC_OscInitTypeDef RCC_OscInitStruct = {0};
	RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};
	uint32_t i;

	/* Undo anything a bootloader (e.g. the Arduino one) left set up before jumping here */
	__disable_irq();
	SysTick->CTRL = 0;
	for (i = 0; i < 8; i++)
	{
		NVIC->ICER[i] = 0xFFFFFFFF;
		NVIC->ICPR[i] = 0xFFFFFFFF;
	}
	MPU->CTRL = 0;
	SCB->VTOR = (uint32_t)g_pfnVectors;	// this program's vector table, wherever it is linked
	__DSB();
	__ISB();
	__enable_irq();

	/* Back to the reset clock tree (HSI 64MHz) so PLL1 can be reprogrammed */
	HAL_RCC_DeInit();

	/* Power supply wiring (write once after power up) and core voltage */
	HAL_PWREx_ConfigSupply(MX_PWR_SUPPLY);
	__HAL_RCC_SYSCFG_CLK_ENABLE();			// H74x/H75x VOS0 uses the SYSCFG overdrive bit
	__HAL_PWR_VOLTAGESCALING_CONFIG(MX_H7_VOS);
	while (!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {}

#ifdef MX_HSE_EN_PORT
	/* Boards that power the HSE oscillator from a GPIO (Portenta H7: PH1 high), set in the device defines */
	RCC->AHB4ENR |= 1UL << (((uint32_t)MX_HSE_EN_PORT - GPIOA_BASE) >> 10);
	(void)RCC->AHB4ENR;
	MX_HSE_EN_PORT->BSRR = 1UL << MX_HSE_EN_PIN;
	MX_HSE_EN_PORT->MODER = (MX_HSE_EN_PORT->MODER & ~(3UL << (MX_HSE_EN_PIN * 2))) | (1UL << (MX_HSE_EN_PIN * 2));
	for (i = 0; i < 640000; i++) __NOP();		// ~10ms at 64MHz HSI for the oscillator to start
#endif

	/* Oscillators and PLL1 */
#if (RCC_OSC_TYPE & 1)
	RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
	#if (RCC_OSC_TYPE == 3)
		RCC_OscInitStruct.HSEState = RCC_HSE_BYPASS;
	#else
		RCC_OscInitStruct.HSEState = RCC_HSE_ON;
	#endif
#else
	RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
	RCC_OscInitStruct.HSIState = RCC_HSI_DIV1;
	RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
#endif

#if (RCC_PLL_SRC)
	RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
	#if (RCC_PLL_SRC == 2)
		RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
	#else
		RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
	#endif
	RCC_OscInitStruct.PLL.PLLM = RCC_PLLM;
	RCC_OscInitStruct.PLL.PLLN = RCC_PLLN;
	RCC_OscInitStruct.PLL.PLLP = RCC_PLLP;
	RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ;
	RCC_OscInitStruct.PLL.PLLR = RCC_PLLR;
	RCC_OscInitStruct.PLL.PLLRGE = MX_H7_PLLRGE;
	RCC_OscInitStruct.PLL.PLLVCOSEL = MX_H7_VCOSEL;
	RCC_OscInitStruct.PLL.PLLFRACN = 0;
#else
	RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
#endif

	if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
	{
		Error_Handler();
	}

	/* System clock and bus dividers */
	RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_D1PCLK1 |
								  RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2 | RCC_CLOCKTYPE_D3PCLK1;
#if (RCC_SYSCLK_SRC == 2)
	RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
#elif (RCC_SYSCLK_SRC == 1)
	RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSE;
#else
	RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
#endif
	RCC_ClkInitStruct.SYSCLKDivider = MX_H7_D1CPRE;
	RCC_ClkInitStruct.AHBCLKDivider = MX_H7_HPRE;
	RCC_ClkInitStruct.APB3CLKDivider = MX_H7_APB_DIV(APB3, RCC_APB3_PRE);
	RCC_ClkInitStruct.APB1CLKDivider = MX_H7_APB_DIV(APB1, RCC_APB1_PRE);
	RCC_ClkInitStruct.APB2CLKDivider = MX_H7_APB_DIV(APB2, RCC_APB2_PRE);
	RCC_ClkInitStruct.APB4CLKDivider = MX_H7_APB_DIV(APB4, RCC_APB4_PRE);

	if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, MX_H7_LATENCY) != HAL_OK)
	{
		Error_Handler();
	}
#if (MX_H7_AXICLK > 185000000)
	__HAL_FLASH_SET_PROGRAM_DELAY(FLASH_PROGRAMMING_DELAY_2);
#elif (MX_H7_AXICLK > 70000000)
	__HAL_FLASH_SET_PROGRAM_DELAY(FLASH_PROGRAMMING_DELAY_1);
#endif

	/* SPI1/2/3 run from PLL1 Q (reset default); without the PLL use per_ck (HSI 64MHz) */
#if (RCC_PLL_SRC == 0)
	PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_SPI123;
	PeriphClkInit.Spi123ClockSelection = RCC_SPI123CLKSOURCE_CLKP;
	HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit);
#endif

	/* SysTick runs from the CPU clock on the H7 */
	HAL_SYSTICK_Config(SystemCoreClock / 1000);
	HAL_SYSTICK_CLKSourceConfig(SYSTICK_CLKSOURCE_HCLK);
}

#else	// STM32H7

void SystemClocksSetup(void)
{
	RCC_ClkInitTypeDef RCC_ClkInitStruct;
	RCC_OscInitTypeDef RCC_OscInitStruct;

	/* Enable Power Control clock */
	__HAL_RCC_PWR_CLK_ENABLE();
  
	/* The voltage scaling allows optimizing the power consumption when the device is 
     clocked below the maximum system frequency, to update the voltage scaling value 
     regarding system frequency refer to product datasheet.  */
#if defined PWR_REGULATOR_VOLTAGE_SCALE1
	__HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);
#endif

	if(RCC_OSC_TYPE)
	{	
	#if defined RCC_OSCILLATORTYPE_HSI48
		if(RCC_OSC_TYPE == 2)
		{
			/* Enable HSI48 Oscillator */
			RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI48;
			RCC_OscInitStruct.HSI48State = RCC_HSI48_ON;
		}
	#endif
		if(RCC_OSC_TYPE & 1)
		{
		/* Enable HSE Oscillator */
		RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;

		/* Bypass HSI Oscillator drive for external oscillator */		
			if(RCC_OSC_TYPE == 3)
		{
			RCC_OscInitStruct.HSEState = RCC_HSE_BYPASS;
		} else {
			RCC_OscInitStruct.HSEState = RCC_HSE_ON;
		}
		}
	} else {
		/* Enable HSI Oscillator */
		RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
		RCC_OscInitStruct.HSIState = RCC_HSI_ON;
		RCC_OscInitStruct.HSICalibrationValue = 0x10;
	}

	if(RCC_PLL_SRC)
	{
		RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
		if(RCC_PLL_SRC == 0x02)
		{
			RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
		}
		
#ifdef RCC_PLLSOURCE_HSI
		if(RCC_PLL_SRC == 0x01)
		{
			RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
		}
#endif

#ifdef RCC_PLLSOURCE_HSI48
		if(RCC_PLL_SRC == 0x03)
		{
			RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI48;
		}
#endif
	}

#if defined(STM32F2) || defined(STM32F4) || defined(STM32F7)
#ifdef RCC_PLLM
	RCC_OscInitStruct.PLL.PLLM = RCC_PLLM;
#endif
#ifdef RCC_PLLN
	RCC_OscInitStruct.PLL.PLLN = RCC_PLLN;
#endif
#ifdef RCC_PLLP
	RCC_OscInitStruct.PLL.PLLP = RCC_PLLP;
#endif
#ifdef RCC_PLLQ
	RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ;
#endif
#ifdef RCC_PLLR
	RCC_OscInitStruct.PLL.PLLR = RCC_PLLR;
#endif
#elif defined(STM32F0)
	RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MULX;
	RCC_OscInitStruct.PLL.PREDIV = RCC_PRE_DIVX;
#elif defined(STM32F3)
	RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MULX;
	#if defined(RCC_PRE_DIV)
		RCC_OscInitStruct.PLL.PREDIV = RCC_PRE_DIVX;
	#elif defined(RCC_HSE_DIV)
		RCC_OscInitStruct.HSEPredivValue = RCC_PRE_DIVX;
	#endif
#endif	

	if(HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
	{
		Error_Handler();
	}

#ifdef CLK_OVRDRV
	/* activate the OverDrive to reach the 180 Mhz Frequency */
	if(HAL_PWREx_ActivateOverDrive() != HAL_OK)
	{
		Error_Handler();
	}
#endif
  
	switch(RCC_SYSCLK_SRC)
	{
		case 1:
				RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSE;
				break;
				
		case 2:
				RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
				break;
#ifdef RCC_OSCILLATORTYPE_HSI48
		case 3:
				RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI48;
				break;
#endif
		
		default:
				RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;		
	}		

	/* Select PLL as system clock source and configure the HCLK, PCLK1 and PCLK2 
	clocks dividers */
#ifdef RCC_CLOCKTYPE_PCLK2	// not available for F0
	RCC_ClkInitStruct.ClockType = (RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2);
#else
	RCC_ClkInitStruct.ClockType = (RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1);
#endif

	RCC_ClkInitStruct.AHBCLKDivider = RCC_AHB_PRE_DIVX;
	RCC_ClkInitStruct.APB1CLKDivider = RCC_APB1_PRE_DIVX;
#ifdef RCC_CLOCKTYPE_PCLK2	// not available for F0
	RCC_ClkInitStruct.APB2CLKDivider = RCC_APB2_PRE_DIVX;
#endif

	if(HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_X) != HAL_OK)
	{
		Error_Handler();
	}

	HAL_SYSTICK_Config(HAL_RCC_GetHCLKFreq()/1000);
	HAL_SYSTICK_CLKSourceConfig(SYSTICK_CLKSOURCE_HCLK);
}

#endif	// STM32H7


