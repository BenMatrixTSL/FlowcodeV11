/*
 * system.h - minimal stand-in for the Renesas FSP BSP "system.h".
 *
 * The vendor CMSIS device headers (R7FA*.h) include "system.h". Flowcode does
 * not use the FSP BSP, so this only declares what the startup code provides.
 */
#ifndef RA_FC_SYSTEM_H
#define RA_FC_SYSTEM_H

#include <stdint.h>

extern uint32_t SystemCoreClock;     /* Core clock in Hz, set by SystemInit() */

void SystemInit(void);

#endif /* RA_FC_SYSTEM_H */
