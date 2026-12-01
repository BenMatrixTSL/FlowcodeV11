// CRC: 3DA5483D3EF86CFE38B5E3C960DE4A45485B4DFC6BA9FBAD3BD86F068823E4C035FBD5A4776A6F3EEC59A7B2A7480528E1AAA3F9717AFC52EAF54DB39CA65553D40765EF942CB299A9B11F738DF98E1546BA50C259EDC3B97BD0DA1C866312FE571B50B6D6AC94E3215B1414B1EE8C20F7554C2496E6A974EE8AA2365E67BACA26B715F2B96140C84D2553EA91C9484CD00804949498501D3BFD37F773CC6AB39A6DA71FF9458762549D34A0D5AD11F3D23B4D5980CD8898AC0E3FE0B2B21DB13D8D04FA925F9501B102E252EF93D75D5E8762EF89D4F832
// REVISION: 3.0
// GUID: 35580B71-1986-417F-90FA-9B7E320923B2
// DATE: 01\12\2026
// DIR: CAL\RE\RE_CAL_Delay.c
/*********************************************************************
 *                  Flowcode CAL Delays File
 *
 * File: AVR_CAL_Delay.c
 *
 * (c) 2011 Matrix Multimedia Ltd.
 * http://www.matrixmultimedia.com
 *
 * Software License Agreement
 *
 * The software supplied herewith by Matrix Multimedia Ltd (the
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
 * 280414 | SK | Created
 */


// Delay by bytes
#define FCI_DELAYBYTE_S(count)     delay_s((count))
#define FCI_DELAYBYTE_MS(count)    delay_ms((count))
#define FCI_DELAYBYTE_US(count)    delay_us((count))

// With watchdog timer
#define FCI_DELAYBYTEWDT_S(count)  Wdt_Delay_S((count))
#define FCI_DELAYBYTEWDT_MS(count) Wdt_Delay_Ms((count))
#define FCI_DELAYBYTEWDT_US(count) delay_us((count))


static void delay_us(uint32_t __us);
static inline void delay_10us(uint32_t __us10);
static inline void delay_ms(uint32_t __ms);
static inline void delay_s(uint32_t __ms);


static void delay_us(uint32_t __us)
{
	__IO uint32_t tNow;
	uint32_t tPrev, tTarget;
	uint32_t us_res = (SysTick->LOAD + 1) / 1000;
	uint16_t cycle = 1;

	if(__us)	// Terminate immediately if the count value is 0
	{
		tNow = SysTick->VAL;	// Sample current SysTick count value (down counter)

		/* Decrement the delay value to compensate for the call overhead */
		
		if(--__us > 999999)		// Limit us delay function to 1s
			__us = 999999;
	
		if(__us >= 1000)		// Each whole ms delay is a full cycle of the SysTick counter
		{
			cycle += (__us / 1000);
			__us %= 1000;
		}
	
		__us *= us_res;		// Delay (after ms removal) = us * resolution
	
		if(__us > tNow)		// Target value will wrap at 0 (result would be -ve)
		{
			tTarget = (tNow + SysTick->LOAD) - __us;	// Calculate wrapped value and allow additional counter cycle
			cycle++;
		} else {
			tTarget = tNow - __us;						// Calculate value without wrap adjustment
		}
	
		while(cycle)
		{
			tPrev = tNow;
			tNow = SysTick->VAL;
		
			/* Compare consecutive samples of the SysTick counter value
				- 	If the current value is greater than the previous value (down counter)
					the counter has wrapped (1ms boundary) */
			if(tNow > tPrev)		
				cycle--;

			/*	-	If the SysTick is on its final cycle (cycle == 1) and the current count value is less than
					the target value, terminate the function by clearing the cycle value */		
			if((cycle == 1) && (tNow <= tTarget))
				cycle--;
		}
	}
}


static inline void delay_10us(uint32_t __us10)
{
	delay_us(__us10 * 10);
}


static inline void delay_ms(uint32_t __ms)
{
	while(__ms--)
		delay_us(1000);
}


static inline void delay_s(uint32_t __s)
{
	while(__s--)
		delay_us(1000000);
}


//Original Byte Delays
void Wdt_Delay_S(char delay);
void Wdt_Delay_Ms(char delay);

//New Int Delays
void FCI_DELAYINT_US(MX_UINT16 Delay);

void FCI_DELAYINT_MS(MX_UINT16 Delay);
void FCI_DELAYINTWDT_MS(MX_UINT16 Delay);

void FCI_DELAYINT_S(MX_UINT16 Delay);
void FCI_DELAYINTWDT_S(MX_UINT16 Delay);



void Wdt_Delay_S(char delay)
{
    char i;
    short j;
    for (i=0; i<delay; i++)
    {
        for (j=0; j<999; j++)
        {
            delay_ms(1); // Delay_Ms(1);
        }
    }
}

void Wdt_Delay_Ms(char delay)
{
    char i;
    for (i=0; i<delay; i++)
    {
        //MX_CLEAR_WATCHDOG;        //Clear Watchdog Timer
        delay_ms(1);
    }
}

void FCI_DELAYINT_US(MX_UINT16 Delay)
{
  	delay_us(Delay);
}

void FCI_DELAYINT_MS(MX_UINT16 Delay)
{
  	delay_ms(Delay);
}

void FCI_DELAYINTWDT_MS(MX_UINT16 Delay)
{
  	Wdt_Delay_Ms(Delay);
}

void FCI_DELAYINT_S(MX_UINT16 Delay)
{
  	delay_s(Delay);
}

void FCI_DELAYINTWDT_S(MX_UINT16 Delay)
{
  	Wdt_Delay_S(Delay);
}

