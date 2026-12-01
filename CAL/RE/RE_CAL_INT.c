// CRC: 3DA5483D3EF86CFE38B5E3C960DE4A4580B070B9710BDA2D32F9DE2C7D04EE6EF9A88A984ACC4CDF275FDEC77EE9D07CE1AAA3F9717AFC52EAF54DB39CA65553D40765EF942CB299A9B11F738DF98E15EAD484966C2D0C0D2E9CBF1714F2F07E805E34CEF37EF11A6B9923D98087DD31B15F134689D7BF1DD52975FFBECFAAFAD5D28649334404C68603385B84850AD13A863A4F8AB447E3B53116421FEC7367944A36F755ACB4ED549D34A0D5AD11F3AF53154E057178FDBEF99D5880072C051CE7A35E3D47D82627FDDD94B8F81F9CD157EA94462C8AB8
// REVISION: 2.0
// GUID: F00A05D3-8EC3-4679-A228-8AA15241BC0B
// DATE: 01\12\2026
// DIR: CAL\RE\RE_CAL_INT.c
// REVISION: 1.0
// GUID: F00A05D3-8EC3-4679-A228-8AA15241BC0B
// DATE: 30\11\2026
// DIR: CAL\RE\RE_CAL_INT.c
/*********************************************************************
 *                  Flowcode CAL Interrupt File
 *
 * File: RE_CAL_INT.c
 *
 * (c) 2026 Matrix TSL
 * http://www.matrixtsl.com
 *
 * Software License Agreement
 *
 * The software supplied herewith by Matrix TSL (the
 * solely and exclusively on the Company's products. The software
 * is owned by the Company, and is protected under applicable
 * copyright laws. All rights are reserved. Any use in violation
 * of the foregoing restrictions may subject the user to criminal
 * sanctions under applicable laws, as well as to civil liability
 * for the breach of the terms and conditions of this licence.
 *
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
 * 301126 |    | Created: interrupt support for Renesas RA
 */

/*
 * Helpers used by the <interrupts> code in the RE chip definitions.
 *
 * On RA every peripheral interrupt reaches the NVIC through the ICU: IELSRn
 * selects which event drives NVIC interrupt n (n = 0..31 on RA4M1), and the
 * handler is IRQn_Handler in the startup vector table. Flowcode uses fixed
 * slots so interrupts never collide:
 *
 *   slot  0- 1  Timer 0 / Timer 1          AGT0 / AGT1 underflow
 *   slot  2-17  IRQ0 .. IRQ15 pins         ICU external pin interrupts
 *   slot 18-21  UART RX  SCI0/1/2/9        receive data full (RXI)
 *   slot 22-25  UART RX  SCI0/1/2/9        receive error (ERI), clears errors
 *   slot 26-31  free
 *
 * Event numbers are from the Renesas FSP (ra4m1 bsp_elc.h).
 */

#ifndef RE_CAL_INT_C
#define RE_CAL_INT_C

#define MX_RA_IELSR_IR		(1UL << 16)

// Route event 'event' to NVIC interrupt 'slot' and enable it
static void MX_RA_IntLink(MX_UINT8 slot, MX_UINT16 event, MX_UINT8 priority)
{
	MX_UINT8 i;

	// An event linked to two slots is not delivered reliably, so drop any other link to it
	for (i = 0; i < (sizeof(R_ICU->IELSR) / sizeof(R_ICU->IELSR[0])); i++)
	{
		if ((i != slot) && ((R_ICU->IELSR[i] & 0x1FFU) == event))
		{
			NVIC_DisableIRQ((IRQn_Type)i);
			R_ICU->IELSR[i] = 0;
			NVIC_ClearPendingIRQ((IRQn_Type)i);
		}
	}

	NVIC_DisableIRQ((IRQn_Type)slot);
	R_ICU->IELSR[slot] = event;					// also clears IR
	NVIC_SetPriority((IRQn_Type)slot, priority);
	NVIC_ClearPendingIRQ((IRQn_Type)slot);
	NVIC_EnableIRQ((IRQn_Type)slot);
}

static void MX_RA_IntUnlink(MX_UINT8 slot)
{
	NVIC_DisableIRQ((IRQn_Type)slot);
	R_ICU->IELSR[slot] = 0;
	NVIC_ClearPendingIRQ((IRQn_Type)slot);
}

// Acknowledge in the ICU - first thing in every handler (as FSP R_BSP_IrqStatusClear)
static inline void MX_RA_IntAck(MX_UINT8 slot)
{
	R_ICU->IELSR[slot] &= ~MX_RA_IELSR_IR;
	(void)R_ICU->IELSR[slot];					// make sure the write completed before returning
}


/* ------------------------------------------------------------------ AGT timers (Timer 0/1)
   AGT counts down from AGT and reloads on underflow, so the period is (AGT + 1) counts.
   AGTMR1.TCK: 000 = PCLKB, 001 = PCLKB/8, 011 = PCLKB/2. AGT0 = MSTPD3, AGT1 = MSTPD2. */

static void MX_RA_AGTSetup(R_AGTX0_Type *agt, MX_UINT8 channel, MX_UINT8 agtmr1)
{
	RA_MSTP_START(MSTPCRD, 3 - channel);
	agt->AGT16.CTRL.AGTCR = 0x04U;				// TSTOP: forced stop, clears the counter
	while (agt->AGT16.CTRL.AGTCR & 0x02U) { }	// TCSTF: wait until stopped
	agt->AGT16.CTRL.AGTMR1 = agtmr1;			// timer mode, count source
	agt->AGT16.CTRL.AGTMR2 = 0U;
	agt->AGT16.CTRL.AGTIOC = 0U;
	agt->AGT16.CTRL.AGTISR = 0U;
	agt->AGT16.CTRL.AGTCMSR = 0U;
}

static inline void MX_RA_AGTAck(R_AGTX0_Type *agt)
{
	agt->AGT16.CTRL.AGTCR &= (MX_UINT8)~0x20U;	// clear TUNDF, keep TSTART
}


/* ------------------------------------------------------------------ IRQ pins
   edge: 0 falling, 1 rising, 2 both, 3 low level (ICU IRQCRn.IRQMD). */

static void MX_RA_IRQPinInit(MX_UINT8 irq, MX_UINT8 port, MX_UINT8 pin, MX_UINT8 edge, MX_UINT8 pullup)
{
	RA_PFS_UNLOCK();
	RA_PFS(port, pin) = 0U;						// GPIO input first
	RA_PFS(port, pin) = RA_PFS_ISEL | (pullup ? RA_PFS_PCR : 0U);
	RA_PFS_LOCK();
	R_ICU->IRQCR[irq] = (MX_UINT8)(edge & 0x03U);
}


/* ------------------------------------------------------------------ SCI receive errors */

static inline void MX_RA_SCIErrorClear(R_SCI0_Type *sci)
{
	MX_UINT8 ssr = sci->SSR;
	(void)sci->RDR;
	sci->SSR = (MX_UINT8)(ssr & ~(R_SCI0_SSR_ORER_Msk | R_SCI0_SSR_FER_Msk | R_SCI0_SSR_PER_Msk));
}

#endif	/* RE_CAL_INT_C */

