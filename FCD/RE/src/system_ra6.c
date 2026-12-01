// CRC: D3A5712EBD65B64EC20166ACC65F83978518504B87A01DBADFA72B6A50BEA7DA603726C713F0BE232800EE7072EDE56AE1AAA3F9717AFC52EAF54DB39CA65553D40765EF942CB299A9B11F738DF98E156BD2AB5C792EEB00CCFCBA4D178F9F3B5FBC3E9CB99D1C72EF122D250599B1ECCC124E775143FE69D7CCD031022A09ED5DD079FACA98121580363F2C22F5D7D7FB4C6FB83FBE1D06927B911FA941A8AF1C005DC9F7ACB165549D34A0D5AD11F38655BD6E6A19B54D44D578734EB688432A5C602AFA26D9EACA71203F3D907500295E1D946A835C79
// REVISION: 3.0
// GUID: B1C2D3E4-F5A6-7890-1234-567890ABCDEF
// DATE: 01\12\2026
// DIR: FCD\RE\src\system_ra6.c
/*
 * RA6M1 / RA6M2 / RA6M3 system initialisation for Flowcode - 120 MHz
 *
 * Clock tree (RA6M1-M3 limits: ICLK/PCLKA/PCLKD/BCLK <= 120 MHz,
 * PCLKB/PCLKC/FCLK <= 60 MHz, PLL input after divider <= 24 MHz):
 *
 *   HOCO 20 MHz (fixed by OFS1, written by the startup code)
 *     -> PLL (input /1, x6) = 120 MHz -> system clock
 *     ICLK  = /1 120 MHz     PCLKA = /1 120 MHz (SCI, SPI)
 *     PCLKB = /2  60 MHz     PCLKC = /2  60 MHz (ADC)
 *     PCLKD = /1 120 MHz (GPT)   BCLK = /1   FCLK = /2 60 MHz
 *
 * Sequence and register fields follow the Renesas FSP (bsp_clocks.c) using the
 * vendor device header. Flash needs 2 wait states (FCACHE.FLWT) above 80 MHz.
 *
 * Not yet verified on RA6 hardware.
 */
#include "ra_device.h"

#ifndef RA4M1_SYSCLK                    /* name kept for racomp.bat compatibility */
    #define RA4M1_SYSCLK 120000000UL
#endif

#if RA4M1_SYSCLK != 120000000UL
    #error "RA6 system init currently supports 120 MHz only"
#endif

uint32_t SystemCoreClock = RA4M1_SYSCLK;

#define RA_SCKDIV(fck, ick, bck, pcka, pckb, pckc, pckd) \
    (((uint32_t)(fck) << 28) | ((uint32_t)(ick) << 24) | ((uint32_t)(bck) << 16) | \
     ((uint32_t)(pcka) << 12) | ((uint32_t)(pckb) << 8) | ((uint32_t)(pckc) << 4) | (uint32_t)(pckd))

/* PLLCCR: PLIDIV = 0 (/1), PLSRCSEL = 1 (HOCO), PLLMUL = 2*6 - 1 = 11 (x6) */
#define RA6_PLLCCR_HOCO_X6  ((uint16_t)((11U << R_SYSTEM_PLLCCR_PLLMUL_Pos) | (1U << R_SYSTEM_PLLCCR_PLSRCSEL_Pos)))

void SystemInit(void)
{
    /* Enable the FPU (CP10/CP11 full access) */
    SCB->CPACR |= (3UL << 20) | (3UL << 22);
    __DSB();
    __ISB();

    RA_PRCR_UNLOCK((1U << 0) | (1U << 1));

    /* High-speed operating mode (reset default, enforced) */
    if (R_SYSTEM->OPCCR != 0U)
    {
        while (R_SYSTEM->OPCCR & (1U << 4)) { }
        R_SYSTEM->OPCCR = 0U;
        while (R_SYSTEM->OPCCR & (1U << 4)) { }
    }

    /* HOCO on and stable */
    R_SYSTEM->HOCOCR = 0U;
    while ((R_SYSTEM->OSCSF & (1U << R_SYSTEM_OSCSF_HOCOSF_Pos)) == 0U) { }

    /* Flash wait states before raising the clock */
    R_FCACHE->FLWT = 2U;

    /* PLL: stop, configure, start, wait for lock */
    R_SYSTEM->PLLCR  = 1U;
    R_SYSTEM->PLLCCR = RA6_PLLCCR_HOCO_X6;
    R_SYSTEM->PLLCR  = 0U;
    while ((R_SYSTEM->OSCSF & (1U << R_SYSTEM_OSCSF_PLLSF_Pos)) == 0U) { }

    /* Dividers, then switch the system clock to the PLL (CKSEL = 101) */
    R_SYSTEM->SCKDIVCR = RA_SCKDIV(1, 0, 0, 0, 1, 1, 0);
    R_SYSTEM->SCKSCR = 5U;
    while (R_SYSTEM->SCKSCR != 5U) { }

    RA_PRCR_LOCK();

    SystemCoreClock = RA4M1_SYSCLK;

    /* Start with no interrupts routed - a bootloader can leave ICU event links and NVIC
       enables behind (see system_ra4m1.c) */
    {
        uint32_t i;
        for (i = 0U; i < (sizeof(R_ICU->IELSR) / sizeof(R_ICU->IELSR[0])); i++)
        {
            R_ICU->IELSR[i] = 0U;
        }
        for (i = 0U; i < (sizeof(NVIC->ICER) / sizeof(NVIC->ICER[0])); i++)
        {
            NVIC->ICER[i] = 0xFFFFFFFFUL;
            NVIC->ICPR[i] = 0xFFFFFFFFUL;
        }
    }

    /* Free-running 1 ms SysTick from the CPU clock, no interrupt (used by the CAL delays) */
    SysTick->CTRL = 0U;
    SysTick->LOAD = (SystemCoreClock / 1000UL) - 1UL;
    SysTick->VAL  = 0U;
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_ENABLE_Msk;
}

