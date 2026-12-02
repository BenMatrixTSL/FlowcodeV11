/* CRC: 1CECFE3DB3A1BD5169AEA98AD43ADE63A7B1B482DE23EA0098F24A8EA4F2D01BE1E91ECB9454A15707F0CF08D42C2ABD7EDBFB413D00296D3AF1F0FF2BEC01C840F95D75065804C8A9B11F738DF98E157294E99413A65A66C08AA2F9AE4F66AD2CB227E1E5F83175C6F45D2E0405E2A20085A59A123E2B62D37518FFFCA206B3212F3B79A3ACCC968AAB4160451A0A6243D66071BC0823F9B714654FE8B8F5F63A7312EFF420337E9758EFE42C9857D77B0F994345963889438343158C4681F295DEB8172177928519F5A1519A28222137BBA28BD2FD4C2E */
/* REVISION: 2.0 */
/* GUID: 46A7402C-1F71-4FBB-BCAE-F88F18675CA5 */
/* DATE: 02\12\2026 */
/* DIR: FCD\ARM\link\stm32f.ld */

/* Generate a link error if heap and stack don't fit into RAM */
_Min_Heap_Size = 0x200;;      /* required amount of heap  */
_Min_Stack_Size = 0x400;; /* required amount of stack */

MEMORY
{
FLASH (rx)      : ORIGIN = 0x08000000, LENGTH = _ROMSIZE
RAM (xrw)       : ORIGIN = 0x20000000, LENGTH = _RAMSIZE
}

_estack = ORIGIN(RAM) + LENGTH(RAM);

/* Stack limit used by Cortex-M33 startup files (H5, U3, WBA) */
PROVIDE(_sstack = _estack - _Min_Stack_Size);
/* Empty BLE mailbox section expected by STM32WB startup files */
PROVIDE(_siMB_MEM2 = 0);
PROVIDE(_sMB_MEM2 = 0);
PROVIDE(_eMB_MEM2 = 0);

ENTRY(Reset_Handler)

SECTIONS
{
  .isr_vector :
  {
    . = ALIGN(4);
    KEEP(*(.isr_vector))
    . = ALIGN(4);
  } >FLASH

  .text :
  {
    . = ALIGN(4);
    *(.text)
    *(.text*)

    KEEP (*(.init))
    KEEP (*(.fini))

    . = ALIGN(4);
    _etext = .;
  } >FLASH

  .rodata :
  {
    . = ALIGN(4);
    *(.rodata)
    *(.rodata*)
    . = ALIGN(4);
  } >FLASH

  _sidata = LOADADDR(.data);

  .data : 
  {
    . = ALIGN(4);
    _sdata = .;
    *(.data)
    *(.data*)

    . = ALIGN(4);
    _edata = .;
  } >RAM AT> FLASH

  . = ALIGN(4);
  .bss :
  {
    _sbss = .;
    __bss_start__ = _sbss;
    *(.bss)
    *(.bss*)
    *(COMMON)

    . = ALIGN(4);
    _ebss = .;
    __bss_end__ = _ebss;
  } >RAM

  /* User_heap_stack section, used to check that there is enough RAM left */
  ._user_heap_stack :
  {
    . = ALIGN(4);
    PROVIDE ( end = . );
    PROVIDE ( _end = . );
    . = . + _Min_Heap_Size;
    . = . + _Min_Stack_Size;
    . = ALIGN(4);
  } >RAM
  
  /DISCARD/ :
  {
    libc.a ( * )
    libm.a ( * )
    libgcc.a ( * )
  }

  .ARM.attributes 0 : { *(.ARM.attributes) }
}
