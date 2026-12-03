/* CRC: E8D8BA6B01C86C3AC01705C895CD4B8E7DB21B6A5C0446411EF7D3B5F1CF2E3EA4410C8AD5ACFB354B46E1BE780F5386A82A31B710B61CEB8677019667BFA6E1B52954F92524ECAE9165698CB813A6847C8D0A497107AD30A9B11F738DF98E1543C55CA5A67D640542D4F7C55DEA7C9A267A91D80697BDF9D7888C7D0D684FA9D97FB9F873E53FB5C8314C8128507569CF8CAB5E50367192753BD7527F51BE9289C3EA3649420342FA7545FFF73C0DCB708EECE5E88D5A149758EFE42C9857D70A53F0248F911F9347AA4356E64E2F35246A09FB6C53715B8D531F270564038E47F47A97AF8C57FD */
/* REVISION: 5.0 */
/* GUID: E3F4A5B6-C7D8-9012-6789-123456789012 */
/* DATE: 03\12\2026 */
/* DIR: FCD\RE\link\ra4m1_boot.ld */


/*
 * Renesas RA4M1 Linker Script (Arduino Uno R4 bootloader offset)
 * App starts at 0x00004000 (after 16KB Arduino bootloader area).
 * Flash: 256KB total, app uses 240KB from offset 0x4000
 * (matches ArduinoCore-renesas FLASH_IMAGE_START = 0x4000, Minima and WiFi)
 * RAM:    32KB at 0x20000000
 *
 * Minima: dfu-util over USB. WiFi: bossac via the ESP32-S3 USB bridge.
 */

_Min_Heap_Size  = 0x200;
_Min_Stack_Size = 0x400;

/* Bootloader occupies 0x00000000-0x00003FFF (16KB) */
_BOOT_SIZE = 0x4000;

MEMORY
{
  FLASH (rx)  : ORIGIN = _BOOT_SIZE, LENGTH = _ROMSIZE - _BOOT_SIZE
  RAM   (xrw) : ORIGIN = 0x20000000, LENGTH = _RAMSIZE
}

_estack = ORIGIN(RAM) + LENGTH(RAM);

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
    KEEP(*(.init))
    KEEP(*(.fini))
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

  ._user_heap_stack :
  {
    . = ALIGN(4);
    PROVIDE(end = .);
    PROVIDE(_end = .);
    . = . + _Min_Heap_Size;
    . = . + _Min_Stack_Size;
    . = ALIGN(4);
  } >RAM

  /DISCARD/ :
  {
    *(.option_setting)            /* bootloader owns the option-setting memory */
    libc.a(*)
    libm.a(*)
    libgcc.a(*)
  }

  .ARM.attributes 0 : { *(.ARM.attributes) }
}

