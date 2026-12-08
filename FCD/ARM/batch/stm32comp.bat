REM CRC: 1CECFE3DB3A1BD5169AEA98AD43ADE631EF0A88FFA736FBD84BE44176323F463C8515F4CD0D20BEBDFE06A9E70103FA105C640EF477B79E0C7881D2E5EEC9BD6959E45E6CA30B9E43CF693D0E7996D2F40F95D75065804C8A9B11F738DF98E15C96E6528AAD9D6D66954F191918D76F05058F85C62E78168DB2117B7F66DFFAB9D4CD39D9819A47B593E224EEC6BA2B1CF18B22880D87C51B667E8BA6E12E6B26FA06B6F4F108199331CCC4A9A2DADF899B5E4011DBDD5202C3050DA273BE4EEEA8CB694E16B5F330D0D51B1D92BD4973257B02A3D931A12D2EF1051E39F543AFA58BCB22F86270C
REM REVISION: 4.0
REM GUID: E810EE73-4726-4718-B23E-B579C5ADBC40
REM DATE: 08\12\2026
REM DIR: FCD\ARM\batch\stm32comp.bat

@setlocal enabledelayedexpansion

@REM These are the calling parameters ...
@REM "$(target)" "$(outdir)" "$(chipalt)" "$(family)" "$(lscript)" "$(clock)" "$(romsize)" "$(ramsize)" "$(compilerstarm)"
@REM Supported families: C0 F0 F1 F2 F3 F4 F7 G0 G4 H5 H7 H7RS L0 L1 L4 L5 N6 U0 U3 U5 WB WBA WL
@PUSHD %~2

@REM Setup the build parameters 
@SET MX_PROJECT=%~1
@SET MX_FAMILY=%~4
@SET MX_LSCRIPT=%~5
@SET MX_DEVICE=STM%~3
@SET MX_HSE_VALUE=%~6
@SET MX_ROMSIZE=%~7
@SET MX_RAMSIZE=%~8
@SET MX_STARM=%~9

@REM Save the cuurent path as we are going to change it
@SET MX_PATH=%PATH%
@REM Setup the path for the tools ...
@PATH=%MX_STARM%gcc\bin

@set OptLevel=s

@REM Core and FPU per STM32 family
@SET FPU_SOFT=-mfloat-abi=soft -D__SOFTFP__
@SET FPU_V4SP=-mfloat-abi=hard -mfpu=fpv4-sp-d16
@SET FPU_V5SP=-mfloat-abi=hard -mfpu=fpv5-sp-d16
@SET FPU_V5DP=-mfloat-abi=hard -mfpu=fpv5-d16
@SET MX_CORE=
@SET MX_FPUType=
@SET MX_EXTRAFLAGS=
@SET MX_EXTRADEFS=

@REM Mainstream
@IF /I "%MX_FAMILY%" == "C0"   (SET MX_CORE=cortex-m0plus& SET "MX_FPUType=%FPU_SOFT%")
@IF /I "%MX_FAMILY%" == "F0"   (SET MX_CORE=cortex-m0&     SET "MX_FPUType=%FPU_SOFT%")
@IF /I "%MX_FAMILY%" == "F1"   (SET MX_CORE=cortex-m3&     SET "MX_FPUType=%FPU_SOFT%")
@IF /I "%MX_FAMILY%" == "F3"   (SET MX_CORE=cortex-m4&     SET "MX_FPUType=%FPU_V4SP%")
@IF /I "%MX_FAMILY%" == "G0"   (SET MX_CORE=cortex-m0plus& SET "MX_FPUType=%FPU_SOFT%")
@IF /I "%MX_FAMILY%" == "G4"   (SET MX_CORE=cortex-m4&     SET "MX_FPUType=%FPU_V4SP%")
@REM High performance
@IF /I "%MX_FAMILY%" == "F2"   (SET MX_CORE=cortex-m3&     SET "MX_FPUType=%FPU_SOFT%")
@IF /I "%MX_FAMILY%" == "F4"   (SET MX_CORE=cortex-m4&     SET "MX_FPUType=%FPU_V4SP%")
@IF /I "%MX_FAMILY%" == "F7"   (SET MX_CORE=cortex-m7&     SET "MX_FPUType=%FPU_V5SP%")
@IF /I "%MX_FAMILY%" == "H5"   (SET MX_CORE=cortex-m33&    SET "MX_FPUType=%FPU_V5SP%")
@IF /I "%MX_FAMILY%" == "H7"   (SET MX_CORE=cortex-m7&     SET "MX_FPUType=%FPU_V5DP%")
@IF /I "%MX_FAMILY%" == "H7RS" (SET MX_CORE=cortex-m7&     SET "MX_FPUType=%FPU_V5DP%")
@IF /I "%MX_FAMILY%" == "N6"   (SET MX_CORE=cortex-m55&    SET "MX_FPUType=-mfloat-abi=hard"& SET MX_EXTRAFLAGS=-mcmse)
@REM Ultra low power
@IF /I "%MX_FAMILY%" == "L0"   (SET MX_CORE=cortex-m0plus& SET "MX_FPUType=%FPU_SOFT%")
@IF /I "%MX_FAMILY%" == "L1"   (SET MX_CORE=cortex-m3&     SET "MX_FPUType=%FPU_SOFT%")
@IF /I "%MX_FAMILY%" == "L4"   (SET MX_CORE=cortex-m4&     SET "MX_FPUType=%FPU_V4SP%")
@IF /I "%MX_FAMILY%" == "L5"   (SET MX_CORE=cortex-m33&    SET "MX_FPUType=%FPU_V5SP%")
@IF /I "%MX_FAMILY%" == "U0"   (SET MX_CORE=cortex-m0plus& SET "MX_FPUType=%FPU_SOFT%")
@IF /I "%MX_FAMILY%" == "U3"   (SET MX_CORE=cortex-m33&    SET "MX_FPUType=%FPU_V5SP%")
@IF /I "%MX_FAMILY%" == "U5"   (SET MX_CORE=cortex-m33&    SET "MX_FPUType=%FPU_V5SP%")
@REM Wireless
@IF /I "%MX_FAMILY%" == "WB"   (SET MX_CORE=cortex-m4&     SET "MX_FPUType=%FPU_V4SP%")
@IF /I "%MX_FAMILY%" == "WBA"  (SET MX_CORE=cortex-m33&    SET "MX_FPUType=%FPU_V5SP%")
@IF /I "%MX_FAMILY%" == "WL"   (SET MX_CORE=cortex-m4&     SET "MX_FPUType=%FPU_SOFT%")

@IF "%MX_CORE%" == "" (
	@ECHO Unsupported STM32 family "%MX_FAMILY%"
	@GOTO Error
	)

@REM H7 dual core parts build for the Cortex-M7 core
@FOR %%P IN (H745 H747 H755 H757) DO @IF NOT "!MX_DEVICE:%%P=!" == "%MX_DEVICE%" SET MX_EXTRADEFS=-DCORE_CM7

@SET MX_DRIVERS=%MX_STARM%stm32cube%MX_FAMILY%\Drivers
@SET MX_DEVDIR=%MX_DRIVERS%\CMSIS\Device\ST\STM32%MX_FAMILY%xx\Source\Templates

@REM Startup file - most parts use startup_<device>.s, WB/WL dual core parts add _cm4, N6 adds _fsbl
@SET MX_STARTUP=
@SET MX_STARTSFX=
@FOR %%S IN ("" "_cm4" "_fsbl") DO @IF NOT DEFINED MX_STARTUP IF EXIST "%MX_DEVDIR%\gcc\startup_%MX_DEVICE%%%~S.s" SET "MX_STARTUP=%MX_DEVDIR%\gcc\startup_%MX_DEVICE%%%~S.s"& SET "MX_STARTSFX=%%~S"
@IF NOT DEFINED MX_STARTUP (
	@ECHO Startup file not found for %MX_DEVICE% in "%MX_DEVDIR%\gcc"
	@GOTO Error
	)
@IF /I "%MX_FAMILY%" == "WL" IF "%MX_STARTSFX%" == "_cm4" SET MX_EXTRADEFS=-DCORE_CM4

@REM System file - N6 only provides the FSBL variant
@SET MX_SYSTEM=%MX_DEVDIR%\system_stm32%MX_FAMILY%xx.c
@IF NOT EXIST "%MX_SYSTEM%" SET MX_SYSTEM=%MX_DEVDIR%\system_stm32%MX_FAMILY%xx_fsbl.c

@SET MX_CC=arm-none-eabi-gcc
@SET MX_COPY=arm-none-eabi-objcopy
@SET MX_DUMP=arm-none-eabi-objdump
@SET MX_SIZE=arm-none-eabi-size
@SET MX_CFLAGS=-mcpu=%MX_CORE% -mthumb %MX_FPUType% %MX_EXTRAFLAGS% -Os
@SET MX_DEFINES=-DSTM32 -DSTM32%MX_FAMILY% -D%MX_DEVICE% -DUSE_HAL_DRIVER -DHSE_VALUE=%MX_HSE_VALUE% %MX_EXTRADEFS%

@SET MX_HEADERS=-I"%MX_DRIVERS%\CMSIS\Include" -I"%MX_DRIVERS%\CMSIS\Device\ST\STM32%MX_FAMILY%xx\Include" -I"%MX_DRIVERS%\STM32%MX_FAMILY%xx_HAL_Driver\Inc" -I"%MX_DRIVERS%\STM32%MX_FAMILY%xx_HAL_Driver\Inc\Legacy" -I"%MX_STARM%inc"

@REM Flowcode FCD include directory (usbd_conf.h) - after the compiler inc so existing headers resolve as before
@SET MX_HEADERS=%MX_HEADERS% -I"%~dp0..\inc"

@REM STM32Cube USB Device Library - used by the USB Serial CAL which compiles the library sources in when required
@SET MX_USBDLIB=%MX_STARM%stm32cube%MX_FAMILY%\Middlewares\ST\STM32_USB_Device_Library
@IF EXIST "%MX_USBDLIB%\Core\Inc\usbd_core.h" SET MX_HEADERS=!MX_HEADERS! -I"%MX_USBDLIB%\Core\Inc" -I"%MX_USBDLIB%\Core\Src" -I"%MX_USBDLIB%\Class\CDC\Inc" -I"%MX_USBDLIB%\Class\CDC\Src"
@REM Infineon Wi-Fi Host Driver (CYW4343W on SDIO, e.g. Arduino Giga R1 WiFi) - used by the STM32H7 WiFi CAL
@SET MX_WHD=%MX_STARM%whd
@IF /I "%MX_FAMILY%" == "H7" IF EXIST "%MX_WHD%\whd_all.c" SET MX_HEADERS=!MX_HEADERS! -I"%MX_WHD%" -I"%MX_WHD%\External\hal" -I"%MX_WHD%\External\rtos" -I"%MX_WHD%\WiFi_Host_Driver\inc" -I"%MX_WHD%\WiFi_Host_Driver\src\include" -I"%MX_WHD%\WiFi_Host_Driver\src" -I"%MX_WHD%\resources" -I"%MX_STARM%lwip" -I"%MX_STARM%lwip\port" -I"%MX_STARM%lwip\src\include"
@SET MX_CTRL=-fmessage-length=0 -fdata-sections -ffunction-sections -std=gnu11 -w -c
@SET MX_HALSRC=%MX_DRIVERS%\STM32%MX_FAMILY%xx_HAL_Driver\Src
@SET MX_OBJECTS=%MX_PROJECT%_%MX_DEVICE%_%MX_HSE_VALUE%
@ECHO.
@ECHO Project %MX_PROJECT% 
@ECHO Device %MX_DEVICE%
@ECHO.

@MKDIR "%MX_OBJECTS%" >nul 2>&1
@REM Compile the project ...
%MX_CC% %MX_CFLAGS% %MX_DEFINES% %MX_HEADERS% %MX_CTRL% "%MX_PROJECT%.c" -o "%MX_OBJECTS%\%MX_PROJECT%.o"
@IF %ERRORLEVEL% NEQ 0 GOTO Error

::HAL Files
::@if not %CompileHAL% == 1 goto :HALdone
@set SrcPath="%MX_HALSRC%\"
@for %%G in (%SrcPath%*.c) do @(set srcFile=%%G
call :MakeObj "%%G"
)
::HALdone

@REM Build the startup objects ...
%MX_CC% %MX_CFLAGS% %MX_DEFINES% %MX_HEADERS% %MX_CTRL% "%MX_STARTUP%" -o "%MX_OBJECTS%\startup.o"
@IF %ERRORLEVEL% NEQ 0 GOTO Error
%MX_CC% %MX_CFLAGS% %MX_DEFINES% %MX_HEADERS% %MX_CTRL% "%MX_SYSTEM%" -o "%MX_OBJECTS%\system.o"
@IF %ERRORLEVEL% NEQ 0 GOTO Error
%MX_CC% %MX_CFLAGS% %MX_DEFINES% %MX_HEADERS% %MX_CTRL% "%MX_STARM%src\syscalls.c" -o "%MX_OBJECTS%\syscalls.o"
@IF %ERRORLEVEL% NEQ 0 GOTO Error
%MX_CC% %MX_CFLAGS% %MX_DEFINES% %MX_HEADERS% %MX_CTRL% "%MX_STARM%src\MX_IRQs.c" -o "%MX_OBJECTS%\MX_IRQs.o"
@IF %ERRORLEVEL% NEQ 0 GOTO Error

@REM Link ...

@cd /D %MX_OBJECTS%

::Make .o file list
@set ObjFileList=
@for %%G in (*.o) do @(set ObjFileName=%%G
call :ListObj
)

@SET MX_LFLAGS=-O -g -w -Wl,-T"%MX_STARM%link\%MX_LSCRIPT%",--gc-sections %MX_CFLAGS% -Xlinker --defsym=_ROMSIZE=%MX_ROMSIZE% -Xlinker --defsym=_RAMSIZE=%MX_RAMSIZE%
%MX_CC% %MX_LFLAGS% %ObjFileList% -o "..\%MX_PROJECT%.elf" -lm 
@IF %ERRORLEVEL% NEQ 0 GOTO Error

@REM elf to hex ...
@REM 
%MX_COPY% -O ihex "..\%MX_PROJECT%.elf" "..\%MX_PROJECT%.hex"
@IF %ERRORLEVEL% NEQ 0 GOTO Error

@REM elf to bin ...
@REM 
%MX_COPY% -O binary "..\%MX_PROJECT%.elf" "..\%MX_PROJECT%.bin"
@IF %ERRORLEVEL% NEQ 0 GOTO Error

@REM Create a list file ...
@REM 
%MX_DUMP% -t -d  -h "..\%MX_PROJECT%.elf" > "%MX_PROJECT%.lst"
@IF %ERRORLEVEL% NEQ 0 GOTO Error

@REM Display memory usage ...
@REM 
%MX_SIZE% -B "..\%MX_PROJECT%.elf"

@ECHO Compilation successful!
@PATH=%MX_PATH%
@POPD
@EXIT 0

@:Error
@ECHO Error(s) in build!
@PATH=%MX_PATH%
@POPD
@EXIT 1


:MakeObj
::Resolve path to filename only
@set ObjFileName=%~n1

::Ignore files ending in template
@set IsTemplate=%ObjFileName:~-8%
@if %IsTemplate% == template goto :FileDone

::Change .c extension to .o
@set ObjFileName=%ObjFileName%.o

::Skip if object already exists
@if exist "%MX_OBJECTS%\%ObjFileName%" goto :FileDone

::Compile .c file and add resulting .o file to project folder
"%MX_CC%" %MX_CFLAGS% %MX_DEFINES% %MX_HEADERS% -O%OptLevel% %MX_CTRL% -o "%MX_OBJECTS%\%ObjFileName%" "%SrcFile%"

:FileDone
@goto :eof


:ListObj
@set ObjFileList=%ObjFileList% "%ObjFileName%"
:ObjDone
@goto :eof
