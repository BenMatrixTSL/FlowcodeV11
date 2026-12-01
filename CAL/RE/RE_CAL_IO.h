// CRC: 3DA5483D3EF86CFE38B5E3C960DE4A459744F5942CE158A6A1265CF6DA70E274011496AE222D8A5BBDA9DACA3792E771E1AAA3F9717AFC52EAF54DB39CA65553D40765EF942CB299A9B11F738DF98E15F9A33461109E367F6C3F7A850ED419A6B813734BB24E9E663C717360A5768576C687AAC25F654685A70AF63161E48A464D72A953811A39D4C32A2705118434EEEB164BABFB0CB80BD65F33C05950CCD69368807D9AC6CCC2549D34A0D5AD11F3A736E3C6F7635C1A0FB0301C44D01B5BF8DB72513B985A87072F880DBB6DFDD32544F23D1CC1FCAE
// REVISION: 4.0
// GUID: 210D4A9A-80B3-47AD-A7D0-E0D63CE69C55
// DATE: 01\12\2026
// DIR: CAL\RE\RE_CAL_IO.h
/*********************************************************************
 *                  Flowcode CAL IO File
 *
 * File: RE_CAL_IO.h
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
 * 301126 |    | Rewritten to the STARM CAL interface on the Renesas FSP
 *        |    | device header (R7FA*.h via ra_device.h)
 */

/*
 * Renesas RA ports are numbered P0xx..P9xx. Flowcode numbers ports from 0 in
 * the chip definition and names them by letter in generated code, so:
 *
 *      Flowcode port   A   B   C   D   E   F   G   H   I   J
 *      RA port         P0  P1  P2  P3  P4  P5  P6  P7  P8  P9
 *
 * Generated code uses the letter (SET_PORT_PIN(B, 11, 1)), components use the
 * lower case port name from their properties (FC_CAL_Bit_High(portb, 11)).
 */

// FC8 Port/Pin macros
#define GET_PORT(p) 					FCP_GET(F,p,0xFFFF,0)
#define GET_PORT_PIN(p,b) 				FCP_GET(B,p,(1<<(b)),(b))
#define GET_PORT_SHIFT(p,s) 			FCP_GET(M,p,0xFFFF,(s))
#define GET_PORT_MASK_SHIFT(p,m,s) 		FCP_GET(M,p,(m),(s))
#define GET_PORT_MASK(p,m) 				FCP_GET(M,p,(m),0)

#define SET_PORT(p,v) 					FCP_SET(F,p,0xFFFF,0,(v))
#define SET_PORT_PIN(p,b,v) 			FCP_SET(B,p,(1<<(b)),(b),((v)?0xFFFF:0))
#define SET_PORT_SHIFT(p,s,v) 			FCP_SET(M,p,0xFFFF,(s),(v))
#define SET_PORT_MASK_SHIFT(p,m,s,v)	FCP_SET(M,p,(m),(s),(v))
#define SET_PORT_MASK(p,m,v)			FCP_SET(M,p,(m),0,(v))

// Port letter -> RA port register block
#define RA_GPIOA	R_PORT0
#define RA_GPIOB	R_PORT1
#define RA_GPIOC	R_PORT2
#define RA_GPIOD	R_PORT3
#define RA_GPIOE	R_PORT4
#define RA_GPIOF	R_PORT5
#define RA_GPIOG	R_PORT6
#define RA_GPIOH	R_PORT7
#define RA_GPIOI	R_PORT8
#define RA_GPIOJ	R_PORT9

typedef R_PORT0_Type	RA_PORT_TypeDef;

#define FCP_GET(Type, Port, Mask, Shift)			FCP_GET_##Type(RA_GPIO##Port, (Mask), (Shift))
#define FCP_SET(Type, Port, Mask, Shift, Source)	FCP_SET_##Type(RA_GPIO##Port, (Mask), (Shift), (Source))

#define FCP_GET_B(Port, Mask, Shift)				(FC_CAL_Port_In_DDR__x((Port), (Mask), (Shift)))
#define FCP_GET_M(Port, Mask, Shift)				(FC_CAL_Port_In_DDR__x((Port), (Mask), (Shift)))
#define FCP_GET_F(Port, Mask, Shift)				(FC_CAL_Port_In_DDR__x((Port), (Mask), (Shift)))

#define FCP_SET_B(Port, Mask, Shift, Source)		FC_CAL_Port_Out_DDR__x((Port), (Mask), (Source))
#define FCP_SET_M(Port, Mask, Shift, Source)		FC_CAL_Port_Out_DDR__x((Port), (Mask), ((Source) << (Shift)))
#define FCP_SET_F(Port, Mask, Shift, Source)		FC_CAL_Port_Out_DDR__x((Port), (Mask), ((Source) << (Shift)))

// Bit macros used by the peripheral CALs and components (Port = porta..portj)
#define FC_CAL_Bit_In_DDR(Port, Tris, Pin)			(FC_CAL_Bit_In_DDR__x((Port), (Pin)))
#define FC_CAL_Bit_High_DDR(Port, Tris, Pin)		FC_CAL_Port_Out_DDR__x((Port), (1UL << (Pin)), (1UL << (Pin)))
#define FC_CAL_Bit_Low_DDR(Port, Tris, Pin)			FC_CAL_Port_Out_DDR__x((Port), (1UL << (Pin)), 0)
#define FC_CAL_Bit_In(Port, Pin)					(FC_CAL_Bit_In__x((Port), (Pin)))
#define FC_CAL_Bit_High(Port, Pin)					FC_CAL_Port_Out__x((Port), (1UL << (Pin)), (1UL << (Pin)))
#define FC_CAL_Bit_Low(Port, Pin)					FC_CAL_Port_Out__x((Port), (1UL << (Pin)), 0)

// Output without touching direction (pin must already be an output)
#define FCP_SET_NODDR(Port, Pin, Value)				(RA_GPIO##Port->PCNTR3 = (Value) ? (1UL << (Pin)) : (1UL << ((Pin) + 16U)))

// Port names used in component properties
#define porta RA_GPIOA
#define PORTA RA_GPIOA
#define trisa RA_GPIOA
#define TRISA RA_GPIOA
#define portb RA_GPIOB
#define PORTB RA_GPIOB
#define trisb RA_GPIOB
#define TRISB RA_GPIOB
#define portc RA_GPIOC
#define PORTC RA_GPIOC
#define trisc RA_GPIOC
#define TRISC RA_GPIOC
#define portd RA_GPIOD
#define PORTD RA_GPIOD
#define trisd RA_GPIOD
#define TRISD RA_GPIOD
#define porte RA_GPIOE
#define PORTE RA_GPIOE
#define trise RA_GPIOE
#define TRISE RA_GPIOE
#define portf RA_GPIOF
#define PORTF RA_GPIOF
#define trisf RA_GPIOF
#define TRISF RA_GPIOF
#define portg RA_GPIOG
#define PORTG RA_GPIOG
#define trisg RA_GPIOG
#define TRISG RA_GPIOG
#define porth RA_GPIOH
#define PORTH RA_GPIOH
#define trish RA_GPIOH
#define TRISH RA_GPIOH
#define porti RA_GPIOI
#define PORTI RA_GPIOI
#define trisi RA_GPIOI
#define TRISI RA_GPIOI
#define portj RA_GPIOJ
#define PORTJ RA_GPIOJ
#define trisj RA_GPIOJ
#define TRISJ RA_GPIOJ

// Port register block -> port number, for code that needs PmnPFS access
#define RA_PORT_NUM(Port)							RA_PORT_INDEX(Port)


