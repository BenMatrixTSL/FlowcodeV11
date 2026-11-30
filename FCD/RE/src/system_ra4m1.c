// CRC: D3A5712EBD65B64EC20166ACC65F83978518504B87A01DBADFA72B6A50BEA7DA68583B1F122668197470EA97906F036E186EF292F6E67B0826724E02FB1A5213A54A2ADCDF3B87E1237188660FCD9BBC2BBB7B1CC80F12CBA9B11F738DF98E15C581E9AFD240ACE9CE64A418CEAD4009B182746A612A3E0ABBAF1211DCCCE02CF6E879F789E207BA677FA6427E5A4DF7E7635E970C637D2AB2724DC9BB937394CB728E224ED01CAC3F6621F1E72156335884D874256A074E549D34A0D5AD11F3DF9A6ED29528DEDAFEE204B37C2CCD6647DAD699EBCF605D6DAE80F1ED87A78E40144AF09ADB914F
// REVISION: 1.0
// GUID: A9B0C1D2-E3F4-5678-2345-789012345678
// DATE: 25\06\2026
// DIR: FCD\RE\src\system_ra4m1.c
/*
 * RA4M1 system initialisation for Flowcode
 *
 * Clock tree (RA4M1 limits: ICLK/PCLKA <= 48 MHz, PCLKB/FCLK <= 32 MHz,
 * PCLKC/PCLKD <= 64 MHz, BCLK must equal PCLKB):
 *
 *   HOCO (24/32/48 MHz, frequency fixed by OFS1 option word) -> system clock
 *     ICLK  = HOCO / 1      CPU
 *     PCLKA = HOCO / 1      SCI, SPI
 *     PCLKB = HOCO / 2      IIC, AGT, register access
 *     PCLKC = HOCO / 1      ADC conversion clock
 *     PCLKD = HOCO / 1      GPT
 *     FCLK  = HOCO / 2      flash interface
 *     BCLK  = HOCO / 2
 *
 * On an Arduino Uno R4 the bootloader's OFS1 selects HOCO = 48 MHz. For a
 * bare chip the startup code writes OFS1 from RA4M1_SYSCLK (racomp.bat).
 *
 * SysTick is left free-running at 1 ms per wrap with no interrupt; the CAL
 * delay routines time against it.
 */
#include "ra_device.h"

#ifndef RA4M1_SYSCLK
    #define RA4M1_SYSCLK 48000000UL
#endif

uint32_t SystemCoreClock = RA4M1_SYSCLK;

#define RA_SCKDIV(fck, ick, bck, pcka, pckb, pckc, pckd) \
    (((uint32_t)(fck) << 28) | ((uint32_t)(ick) << 24) | ((uint32_t)(bck) << 16) | \
     ((uint32_t)(pcka) << 12) | ((uint32_t)(pckb) << 8) | ((uint32_t)(pckc) << 4) | (uint32_t)(pckd))

void SystemInit(void)
{
    /* Enable the FPU (CP10/CP11 full access) - code is built with -mfloat-abi=hard */
    SCB->CPACR |= (3UL << 20) | (3UL << 22);
    __DSB();
    __ISB();

    /* Unlock clock generation (PRC0) and low power / operating mode (PRC1) registers */
    RA_PRCR_UNLOCK((1U << 0) | (1U << 1));

    /* High-speed operating mode is required above 32 MHz (OPCM = 0) */
    if (R_SYSTEM->OPCCR != 0U)
    {
        while (R_SYSTEM->OPCCR & (1U << 4)) { }      /* OPCMTSF: wait for any transition */
        R_SYSTEM->OPCCR = 0U;
        while (R_SYSTEM->OPCCR & (1U << 4)) { }
    }

    /* Start the HOCO (frequency comes from OFS1) and wait for it to stabilise */
    R_SYSTEM->HOCOCR = 0U;
    while ((R_SYSTEM->OSCSF & 0x01U) == 0U) { }      /* HOCOSF */

    /* One flash wait state above 32 MHz - must be set before ICLK is raised */
#if RA4M1_SYSCLK > 32000000UL
    R_SYSTEM->MEMWAIT = 1U;
#else
    R_SYSTEM->MEMWAIT = 0U;
#endif

    /* Dividers first (values are log2 of the division ratio), then select HOCO */
#if RA4M1_SYSCLK > 32000000UL
    R_SYSTEM->SCKDIVCR = RA_SCKDIV(1, 0, 1, 0, 1, 0, 0);   /* FCLK, BCLK, PCLKB = /2 */
#else
    R_SYSTEM->SCKDIVCR = RA_SCKDIV(0, 0, 0, 0, 0, 0, 0);
#endif
    R_SYSTEM->SCKSCR = 0U;                                  /* CKSEL = 000: HOCO */
    while (R_SYSTEM->SCKSCR != 0U) { }

    RA_PRCR_LOCK();

    SystemCoreClock = RA4M1_SYSCLK;

    /* Free-running 1 ms SysTick from the CPU clock, no interrupt */
    SysTick->CTRL = 0U;
    SysTick->LOAD = (SystemCoreClock / 1000UL) - 1UL;
    SysTick->VAL  = 0U;
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_ENABLE_Msk;
}
