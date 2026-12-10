// CRC: 20C35A1E87BE6D5C727502197CD041A7B491451D5915BA6B046B33DA966607B867A9E646346A0E58656E0C7CA00928D009E276128AF11B6F56996EC7634A95AFD40765EF942CB299A9B11F738DF98E157F52709C4E2C87918B781DBC581E2B8305DFA73B215499A86739DED14638F0291905D7DBDFD29F9AB852FA43BEF6064CBB4EB62AC05DB85FB4C1760B84D63F3A7A70645FC0A1ABE7B1265FC4F3AC8DB72C2D21A7CF10EADA549D34A0D5AD11F364B7A855C7EC6E417BC8E0602D1691E6D6F017D6152C0308ACA9CE2DF1EA8436E42CFE37638C9748
// REVISION: 2.0
// GUID: 18E650A8-5C27-4CE6-AD30-AB8B086B6528
// DATE: 10\12\2026
// DIR: CAL\PIC\PIC_CAL_FLASH.c
/*********************************************************************
 *                  Flowcode CAL Flash File
 *
 * File: PIC_CAL_Flash.c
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
 * 010911 | BR | Created
 *
 *
 *
 */



#ifndef MX_FLASH_CAL_LAYER
	#define MX_FLASH_CAL_LAYER


	#if (MX_FLASH_TYPE == 1)		//Enhanced mid-range PIC12/PIC16 (12F1xxx, 16F1xxx, 16F15xxx, 16F18xxx...)

		//Program memory is word addressed with 14-bit instruction words. Erase works on a row (16 or 32 words, the
		//low address bits are ignored) and writes go through the write latches, one latch row at a time; the latch
		//count comes from the chip definition (rowinstcount). Latches loaded with 0x3FFF leave that word unchanged,
		//so single words can be written into an erased area. Every latch load needs the unlock sequence.
		#if defined (_NVMCON1_LWLO_POSN)			//16F15xxx, 16F18xxx
			#define MX_FLASH_ADRL			NVMADRL
			#define MX_FLASH_ADRH			NVMADRH
			#define MX_FLASH_DATL			NVMDATL
			#define MX_FLASH_DATH			NVMDATH
			#define MX_FLASH_CON1			NVMCON1bits
			#define MX_FLASH_CON2			NVMCON2
			#define MX_FLASH_SELECT()		NVMCON1bits.NVMREGS = 0
		#elif defined (_PMCON1_LWLO_POSN)			//16F145x, 16F150x, 16F16xx, 16F17xx, 12F1501...
			#define MX_FLASH_ADRL			PMADRL
			#define MX_FLASH_ADRH			PMADRH
			#define MX_FLASH_DATL			PMDATL
			#define MX_FLASH_DATH			PMDATH
			#define MX_FLASH_CON1			PMCON1bits
			#define MX_FLASH_CON2			PMCON2
			#define MX_FLASH_SELECT()		PMCON1bits.CFGS = 0
		#elif defined (_EECON1_LWLO_POSN)			//16F182x, 16F193x, 12F1822, 12F1840... (shared with data EEPROM)
			#define MX_FLASH_ADRL			EEADRL
			#define MX_FLASH_ADRH			EEADRH
			#define MX_FLASH_DATL			EEDATL
			#define MX_FLASH_DATH			EEDATH
			#define MX_FLASH_CON1			EECON1bits
			#define MX_FLASH_CON2			EECON2
			#define MX_FLASH_SELECT()		EECON1bits.CFGS = 0; EECON1bits.EEPGD = 1
		#else
			#error "Flash EEPROM: this chip has no supported program memory write registers"
		#endif

		#ifndef MX_FLASH_ROW_SIZE
			#define MX_FLASH_ROW_SIZE		32		//Write latches per row
		#endif

		static void MX_FLASH_MID_SetAddress (MX_UINT32 Address)
		{
			MX_FLASH_ADRL = (MX_UINT8) Address;
			MX_FLASH_ADRH = (MX_UINT8) (Address >> 8);
		}

		//Unlock sequence and start the operation set up in CON1. The CPU stalls until it has finished.
		static void MX_FLASH_MID_Unlock (void)
		{
			MX_UINT8 gie = INTCONbits.GIE;

			INTCONbits.GIE = 0;
			MX_FLASH_CON2 = 0x55;
			MX_FLASH_CON2 = 0xAA;
			MX_FLASH_CON1.WR = 1;
			NOP();
			NOP();
			INTCONbits.GIE = gie;
		}

		//Write Count words starting at Address, one latch row at a time
		static void MX_FLASH_MID_WriteWords (MX_UINT32 Address, MX_UINT16 *Data, MX_UINT16 Count)
		{
			MX_UINT32 Row, Addr;
			MX_UINT32 End = Address + Count;
			MX_UINT16 Word;
			MX_UINT8 Idx;

			MX_FLASH_SELECT();
			MX_FLASH_CON1.FREE = 0;
			MX_FLASH_CON1.WREN = 1;
			while (Address < End)
			{
				Row = Address & ~((MX_UINT32) (MX_FLASH_ROW_SIZE - 1));
				MX_FLASH_CON1.LWLO = 1;							//Load the latches only
				for (Idx = 0; Idx < MX_FLASH_ROW_SIZE; Idx++)
				{
					Addr = Row + Idx;
					if ((Addr >= Address) && (Addr < End))
						Word = *Data++;
					else
						Word = 0x3FFF;								//Leave this word unchanged
					MX_FLASH_MID_SetAddress (Addr);
					MX_FLASH_DATL = (MX_UINT8) Word;
					MX_FLASH_DATH = (MX_UINT8) (Word >> 8) & 0x3F;
					if (Idx == (MX_FLASH_ROW_SIZE - 1))
						MX_FLASH_CON1.LWLO = 0;						//Last latch - write the row
					MX_FLASH_MID_Unlock ();
				}
				Address = Row + MX_FLASH_ROW_SIZE;
			}
			MX_FLASH_CON1.WREN = 0;
		}

		void MX_FLASH_EraseAll (MX_BOOL Aux)
		{
			//Not supported - erasing all of program memory would erase the running program
		}

		void MX_FLASH_ErasePage (MX_UINT32 Address)
		{
			MX_FLASH_MID_SetAddress (Address);				//Any address inside the erase row
			MX_FLASH_SELECT();
			MX_FLASH_CON1.FREE = 1;
			MX_FLASH_CON1.WREN = 1;
			MX_FLASH_MID_Unlock ();
			MX_FLASH_CON1.WREN = 0;
			MX_FLASH_CON1.FREE = 0;
		}

		void MX_FLASH_ReadInstruction (MX_UINT32 Address, MX_UINT32 *Data)
		{
			MX_FLASH_MID_SetAddress (Address);
			MX_FLASH_SELECT();
			MX_FLASH_CON1.RD = 1;
			NOP();
			NOP();
			Data[0] = ((MX_UINT16) MX_FLASH_DATH << 8) | MX_FLASH_DATL;
		}

		void MX_FLASH_WriteInstruction (MX_UINT32 Address, MX_UINT16 *Data)
		{
			MX_FLASH_MID_WriteWords (Address, Data, 1);
		}

		void MX_FLASH_WriteInstructionRow (MX_UINT32 Address, MX_UINT16 *Data)
		{
			MX_FLASH_MID_WriteWords (Address, Data, MX_FLASH_ROW_SIZE);
		}

	#endif		//#if (MX_FLASH_TYPE == 1)


	#if (MX_FLASH_TYPE == 2)

		MX_Union32 MxConv;

		void MX_FLASH_EraseAll (MX_BOOL Aux)
		{

		}

		void MX_FLASH_ErasePage (MX_UINT32 Address)
		{

		}

		void MX_FLASH_ReadInstruction (MX_UINT32 Address, MX_UINT16 *Data)
		{

		}

		void MX_FLASH_WriteInstruction (MX_UINT32 Address, MX_UINT16 *Data)
		{

		}

		void MX_FLASH_WriteInstructionRow (MX_UINT32 Address, MX_UINT16 *Data)
		{

		}

	#endif		//#if (MX_FLASH_TYPE == 2)


	#if (MX_FLASH_TYPE == 3)		//PIC18 with EECON1 + table pointer (18F2553, K20, K22, K50, K80...)

		//Program memory is byte addressed (2 bytes per instruction word). The erase block size is set by the chip
		//(the low address bits are ignored by the hardware). Writes go through the holding registers, one write
		//block (row) at a time; the row size comes from the chip definition (rowinstcount = write block bytes / 2).
		//Bytes left at 0xFF in the holding registers are not changed by the write, so single words can be written
		//into an erased area.
		#ifndef MX_FLASH_ROW_SIZE
			#define MX_FLASH_ROW_SIZE			16		//Instruction words per row
		#endif
		#define MX_FLASH_PIC18_WRITE_BYTES		(MX_FLASH_ROW_SIZE * 2)

		static void MX_FLASH_PIC18_SetPointer (MX_UINT32 Address)
		{
			TBLPTRU = (MX_UINT8) (Address >> 16);
			TBLPTRH = (MX_UINT8) (Address >> 8);
			TBLPTRL = (MX_UINT8) Address;
		}

		//Unlock sequence, then start the erase (Erase = 1) or holding register write (Erase = 0).
		//The CPU stalls until the operation has finished.
		static void MX_FLASH_PIC18_Start (MX_UINT8 Erase)
		{
			MX_UINT8 gie = INTCONbits.GIE;

			#ifdef _EECON1_EEPGD_POSN				//Chips without data EEPROM (e.g. 18F2450) have no EEPGD bit
				EECON1bits.EEPGD = 1;				//Program memory
			#endif
			EECON1bits.CFGS = 0;
			EECON1bits.FREE = Erase;
			EECON1bits.WREN = 1;
			INTCONbits.GIE = 0;
			EECON2 = 0x55;
			EECON2 = 0xAA;
			EECON1bits.WR = 1;
			NOP();
			INTCONbits.GIE = gie;
			EECON1bits.WREN = 0;
		}

		//Write Count words starting at Address, one holding register block at a time
		static void MX_FLASH_PIC18_WriteWords (MX_UINT32 Address, MX_UINT16 *Data, MX_UINT16 Count)
		{
			MX_UINT32 Block;
			MX_UINT8 Idx, Byte;
			MX_UINT32 End = Address + ((MX_UINT32) Count << 1);

			Address = Address & ~((MX_UINT32) 1);
			while (Address < End)
			{
				Block = Address & ~((MX_UINT32) (MX_FLASH_PIC18_WRITE_BYTES - 1));
				MX_FLASH_PIC18_SetPointer (Block);
				for (Idx = 0; Idx < MX_FLASH_PIC18_WRITE_BYTES; Idx++)
				{
					if (((Block + Idx) >= Address) && ((Block + Idx) < End))
					{
						if (Idx & 1)
							Byte = (MX_UINT8) (*Data++ >> 8);
						else
							Byte = (MX_UINT8) *Data;
					}
					else
						Byte = 0xFF;						//Leave this byte unchanged
					TABLAT = Byte;
					if (Idx < (MX_FLASH_PIC18_WRITE_BYTES - 1))
						asm("TBLWT*+");
					else
						asm("TBLWT*");						//Keep the pointer inside the block for the write
				}
				MX_FLASH_PIC18_Start (0);
				Address = Block + MX_FLASH_PIC18_WRITE_BYTES;
			}
		}

		void MX_FLASH_EraseAll (MX_BOOL Aux)
		{
			//Not supported - erasing all of program memory would erase the running program
		}

		void MX_FLASH_ErasePage (MX_UINT32 Address)
		{
			MX_FLASH_PIC18_SetPointer (Address);		//Any address inside the erase block
			MX_FLASH_PIC18_Start (1);
		}

		void MX_FLASH_ReadInstruction (MX_UINT32 Address, MX_UINT32 *Data)
		{
			MX_UINT8 lo;

			MX_FLASH_PIC18_SetPointer (Address);
			asm("TBLRD*+");
			lo = TABLAT;
			asm("TBLRD*+");
			Data[0] = ((MX_UINT16) TABLAT << 8) | lo;
		}

		void MX_FLASH_WriteInstruction (MX_UINT32 Address, MX_UINT16 *Data)
		{
			MX_FLASH_PIC18_WriteWords (Address, Data, 1);
		}

		void MX_FLASH_WriteInstructionRow (MX_UINT32 Address, MX_UINT16 *Data)
		{
			MX_FLASH_PIC18_WriteWords (Address, Data, MX_FLASH_ROW_SIZE);
		}

	#endif		//#if (MX_FLASH_TYPE == 3)





	//Generic read routine - let the compiler do the work.
	char ReadFlash(long address)
	{
		char a;
		#if defined (_PIC_H_)				//10F / 12F /16F
			#if defined(__FLASHTYPE)
				a = FLASH_READ(address);
			#else
				#error "Sorry your selected target chip does not have Flash read capabilities";
			#endif
		#else								//18F
			_LOAD_TBLPTR(address);
			asm("TBLRD*+");
			a = TABLAT;
		#endif
		return a;
	}


#endif		//#define MX_FLASH_CAL_LAYER







