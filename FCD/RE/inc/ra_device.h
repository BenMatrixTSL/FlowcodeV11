// CRC: 56ACC9821434AD1AE7DB748CB428C8DF0CAE1D338CAB4EDD4C30F11DB55DF968A3F0625FA2EFFC993427DDF509364EFEE1AAA3F9717AFC52EAF54DB39CA65553D40765EF942CB299A9B11F738DF98E158DF26D254F67FF1254EBC21A3E684E78952F6F35300928E9C50570BC7554CFBF9745960B1F85F347BD86C175A2F9D90832448B542887DF2CDC29849D86897CBAEEE0A35CA442E07C76746B95EC3DDAFA9E5B560AA32FAAB7549D34A0D5AD11F3159EF157DD7972B55516529B1CCC2D71C0FAC3929A7B64AB76D3E34736BD7539F516F4BDFF4A1CBE
// REVISION: 2.0
// GUID: 4C65E746-B65C-4449-AE05-2EB05B22ECA2
// DATE: 01\12\2026
// DIR: FCD\RE\inc\ra_device.h
/*
 * ra_device.h - Flowcode Renesas RA device selection
 *
 * Pulls in the official Renesas CMSIS device header (from the Renesas FSP,
 * BSD-3-Clause, unmodified) for the part named by the -D<chipalt> define that
 * racomp.bat passes, plus a few helpers shared by the startup code and the CAL.
 *
 * All register access in the RE CAL goes through these vendor definitions so
 * that addresses and bit positions are correct by construction.
 */
#ifndef RA_DEVICE_H
#define RA_DEVICE_H

#include <stdint.h>

/* The FSP normally supplies IRQn_Type from its BSP. Only the core exceptions
   are named here; RA peripheral interrupts are routed through the ICU event
   link (IELSRn) and are referred to by number 0..95. */
typedef enum IRQn
{
    Reset_IRQn            = -15,
    NonMaskableInt_IRQn   = -14,
    HardFault_IRQn        = -13,
    MemoryManagement_IRQn = -12,
    BusFault_IRQn         = -11,
    UsageFault_IRQn       = -10,
    SVCall_IRQn           = -5,
    DebugMonitor_IRQn     = -4,
    PendSV_IRQn           = -2,
    SysTick_IRQn          = -1
} IRQn_Type;

#if defined(RA4M1)
    #include "R7FA4M1AB.h"
    #define RA_ICU_EVENT_LINKS      32U     /* IELSR0..31 / NVIC IRQ0..31 */
#elif defined(RA6M1)
    #include "R7FA6M1AD.h"
    #define RA_ICU_EVENT_LINKS      96U
#elif defined(RA6M2)
    #include "R7FA6M2AF.h"
    #define RA_ICU_EVENT_LINKS      96U
#elif defined(RA6M3)
    #include "R7FA6M3AH.h"
    #define RA_ICU_EVENT_LINKS      96U
#else
    #error "Unknown Renesas RA device: expected -DRA4M1, -DRA6M1, -DRA6M2 or -DRA6M3 from racomp.bat"
#endif

/* ---------------------------------------------------------------------------
   Register write protection
   --------------------------------------------------------------------------- */

/* PRCR: PRC0 = clock generation, PRC1 = low power modes / module stop, PRC3 = LVD */
#define RA_PRCR_KEY             (0xA500U)
#define RA_PRCR_UNLOCK(bits)    (R_SYSTEM->PRCR = (uint16_t)(RA_PRCR_KEY | (bits)))
#define RA_PRCR_LOCK()          (R_SYSTEM->PRCR = (uint16_t)RA_PRCR_KEY)

/* PFS write enable: B0WI must be cleared before PFSWE can be set, and set again after. */
#define RA_PFS_UNLOCK()         do { R_PMISC->PWPR = 0U; R_PMISC->PWPR = (1U << 6); } while (0)
#define RA_PFS_LOCK()           do { R_PMISC->PWPR = 0U; R_PMISC->PWPR = (1U << 7); } while (0)

/* ---------------------------------------------------------------------------
   Pin function select (PmnPFS) access, port 0..9 pin 0..15
   --------------------------------------------------------------------------- */
#define RA_PFS(port, pin)       (R_PFS->PORT[(port)].PIN[(pin)].PmnPFS)

#define RA_PFS_PODR             (1UL << 0)
#define RA_PFS_PIDR             (1UL << 1)
#define RA_PFS_PDR              (1UL << 2)
#define RA_PFS_PCR              (1UL << 4)      /* Pull-up enable */
#define RA_PFS_NCODR            (1UL << 6)      /* N-channel open drain */
#define RA_PFS_DSCR_MID         (1UL << 10)     /* Middle drive (bits 11:10) */
#define RA_PFS_ISEL             (1UL << 14)     /* IRQ input enable */
#define RA_PFS_ASEL             (1UL << 15)     /* Analog input enable */
#define RA_PFS_PMR              (1UL << 16)     /* Peripheral mode */
#define RA_PFS_PSEL(x)          (((uint32_t)(x) & 0x1FUL) << 24)

/* PSEL codes (Renesas FSP IOPORT_PERIPHERAL_*). On RA the code depends only on
   the peripheral, not on the pin, so the CAL derives it rather than relying on
   per-pin values from the chip definition. */
#define RA_PSEL_AGT             (0x01U)
#define RA_PSEL_GPT             (0x03U)     /* GTIOCnA / GTIOCnB */
#define RA_PSEL_SCI_EVEN        (0x04U)     /* SCI0, 2, 4, 6, 8 */
#define RA_PSEL_SCI_ODD         (0x05U)     /* SCI1, 3, 5, 7, 9 */
#define RA_PSEL_SCI(ch)         (((ch) & 1U) ? RA_PSEL_SCI_ODD : RA_PSEL_SCI_EVEN)
#define RA_PSEL_SPI             (0x06U)
#define RA_PSEL_IIC             (0x07U)
#define RA_PSEL_RTC             (0x09U)     /* CLKOUT / comparator / RTCOUT */
#define RA_PSEL_CAN             (0x10U)
#define RA_PSEL_USB_FS          (0x13U)

/* Port register block -> port number (0..9) */
#define RA_PORT_INDEX(PORT)     ((uint32_t)(((uint32_t)(PORT) - R_PORT0_BASE) / (R_PORT1_BASE - R_PORT0_BASE)))

/* Route a pin to a peripheral (psel = PSEL code from the RA hardware manual
   "Peripheral select settings" table). Extra PFS bits (e.g. RA_PFS_PCR,
   RA_PFS_NCODR) may be ORed into 'extra'. */
static inline void RA_PinPeripheral(uint32_t port, uint32_t pin, uint32_t psel, uint32_t extra)
{
    RA_PFS_UNLOCK();
    RA_PFS(port, pin) = 0U;                                 /* GPIO input first, as the HWM requires */
    RA_PFS(port, pin) = RA_PFS_PSEL(psel) | extra;
    RA_PFS(port, pin) = RA_PFS_PSEL(psel) | extra | RA_PFS_PMR;
    RA_PFS_LOCK();
}

/* Return a pin to plain GPIO (clears peripheral and analog selection, keeps pull-up/open drain). */
static inline void RA_PinGPIO(uint32_t port, uint32_t pin)
{
    RA_PFS_UNLOCK();
    RA_PFS(port, pin) &= ~(RA_PFS_PMR | RA_PFS_ASEL | RA_PFS_ISEL | RA_PFS_PSEL(0x1FU));
    RA_PFS_LOCK();
}

/* Configure a pin as an analog input (for the ADC / DAC). */
static inline void RA_PinAnalog(uint32_t port, uint32_t pin)
{
    RA_PFS_UNLOCK();
    RA_PFS(port, pin) = RA_PFS_ASEL;
    RA_PFS_LOCK();
}

/* ---------------------------------------------------------------------------
   Module stop control (clear bit = module running). MSTPCRA lives in R_SYSTEM,
   MSTPCRB..D in R_MSTP. All need PRCR.PRC1.
   --------------------------------------------------------------------------- */
#define RA_MSTP_START(reg, bit) do { RA_PRCR_UNLOCK(1U << 1); R_MSTP->reg &= ~(1UL << (bit)); RA_PRCR_LOCK(); } while (0)
#define RA_MSTP_STOP(reg, bit)  do { RA_PRCR_UNLOCK(1U << 1); R_MSTP->reg |=  (1UL << (bit)); RA_PRCR_LOCK(); } while (0)

/* Peripheral clock frequencies set up by SystemInit (Hz). */
extern uint32_t SystemCoreClock;
#define RA_ICLK_HZ              (SystemCoreClock)
#if defined(RA4M1)
    #define RA_PCLKA_HZ         (SystemCoreClock)           /* SCI, SPI */
    #define RA_PCLKB_HZ         (SystemCoreClock / 2U)      /* IIC, AGT */
    #define RA_PCLKC_HZ         (SystemCoreClock)           /* ADC conversion clock */
    #define RA_PCLKD_HZ         (SystemCoreClock)           /* GPT */
#else   /* RA6M1/M2/M3 at 120 MHz: PCLKA 120, PCLKB 60, PCLKC 60, PCLKD 120 */
    #define RA_PCLKA_HZ         (SystemCoreClock)
    #define RA_PCLKB_HZ         (SystemCoreClock / 2U)
    #define RA_PCLKC_HZ         (SystemCoreClock / 2U)
    #define RA_PCLKD_HZ         (SystemCoreClock)
#endif

#endif /* RA_DEVICE_H */
