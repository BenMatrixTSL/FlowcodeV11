// CRC: 3DA5483D3EF86CFE38B5E3C960DE4A4527EBBBC281F9F42D180DC3EABA5353AA52F139388AA85E702571B88982CB4427E1AAA3F9717AFC52EAF54DB39CA65553D40765EF942CB299A9B11F738DF98E1503C38EBC1543712D831FCEC2681F2E83ACE49407DD0B7BF1806BCE2932F9F6121A1733B0CE97F67CA1D3F0A2F5BA0202080838A9569823BF1B84C62830C317E3A93B7ECCC72D6EC52ABBA0F09DCE83090D5A5F465F025AE6549D34A0D5AD11F362E11EFF8E9B24D3E9A3AFA934CE8F081B0DA9998103967259A43852AB18B119835CEFDAC0E534C9
// REVISION: 2.0
// GUID: 6C2B9E14-3D7A-4F05-9B81-52E0A7C4D193
// DATE: 01\12\2026
// DIR: CAL\RE\RE_CAL_TIME.c
// REVISION: 1.0
// GUID: 6C2B9E14-3D7A-4F05-9B81-52E0A7C4D193
// DATE: 30\11\2026
// DIR: CAL\RE\RE_CAL_TIME.c
/*********************************************************************
 *                  Flowcode CAL Time File
 *
 * File: RE_CAL_TIME.c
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
 * 301126 |    | Created: C library clock (time, gettimeofday, settimeofday)
 */

/*
 * Gives the standard C time functions a running clock on Renesas RA, so code
 * written for the ESP32 (e.g. the Real Time Clock (ESP32) component: time(),
 * localtime_r(), mktime(), settimeofday()) works unchanged.
 *
 * The clock counts SysTick interrupts (1 ms, from SystemInit). SysTick keeps
 * running free for the CAL delays exactly as before; the interrupt is only
 * switched on the first time the clock is read or set, and costs a few
 * cycles per millisecond. Accuracy is that of the HOCO (about +/-1 %), so
 * set it from a time server regularly (on the UNO R4 WiFi the WLAN (ESP32)
 * component can fetch network time from the ESP32-S3).
 *
 * Counts in 32-bit seconds (time_t is 32-bit with this toolchain).
 */

#ifndef RE_CAL_TIME_C
#define RE_CAL_TIME_C

#include <time.h>
#include <sys/time.h>

static volatile MX_UINT32 re_time_secs = 0;		// seconds since the clock started
static volatile MX_UINT16 re_time_msec = 0;		// milliseconds within the current second
static MX_SINT32 re_time_offset = 0;			// epoch time when re_time_secs was 0
static MX_UINT8 re_time_running = 0;

void SysTick_Handler(void)
{
	if (++re_time_msec >= 1000U)
	{
		re_time_msec = 0;
		re_time_secs++;
	}
}

static void re_time_start(void)
{
	if (!re_time_running)
	{
		re_time_running = 1;
		NVIC_SetPriority(SysTick_IRQn, (1UL << __NVIC_PRIO_BITS) - 1UL);	// lowest priority
		SysTick->CTRL |= SysTick_CTRL_TICKINT_Msk;
	}
}

// Consistent snapshot of the running counters
static void re_time_now(MX_UINT32 *secs, MX_UINT16 *msec)
{
	MX_UINT32 s;
	MX_UINT16 m;
	do
	{
		s = re_time_secs;
		m = re_time_msec;
	} while (s != re_time_secs);
	*secs = s;
	*msec = m;
}

// newlib calls this for time() and gettimeofday()
int _gettimeofday(struct timeval *tv, void *tz)
{
	MX_UINT32 s;
	MX_UINT16 m;
	(void)tz;
	re_time_start();
	re_time_now(&s, &m);
	if (tv)
	{
		tv->tv_sec = (time_t)(re_time_offset + (MX_SINT32)s);
		tv->tv_usec = (suseconds_t)m * 1000;
	}
	return 0;
}

int settimeofday(const struct timeval *tv, const struct timezone *tz)
{
	(void)tz;
	re_time_start();
	if (tv)
	{
		__disable_irq();
		re_time_msec = (MX_UINT16)((tv->tv_usec / 1000) % 1000);
		re_time_offset = (MX_SINT32)tv->tv_sec - (MX_SINT32)re_time_secs;
		__enable_irq();
	}
	return 0;
}

#endif	/* RE_CAL_TIME_C */

