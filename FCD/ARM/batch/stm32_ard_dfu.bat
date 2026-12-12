REM CRC: 1CECFE3DB3A1BD5169AEA98AD43ADE631EF0A88FFA736FBD84BE44176323F463D4F7F38BE5826988B3CCE28D6EDE7F33D7C522CEB9FA1D6AD5384666C35E7A3D16B7C00C5C2A7C42ED1C6AE80F0EBC612BBB7B1CC80F12CBA9B11F738DF98E15B32387D7F2485182D4D75041580854EFF5856E6917012EA033E39D61B5C190604CAF92DD70E50026549AE9D357239F6552A66DE510DD3CC230EFD63CC12257CF410CE33B94E34EA5AFB8F4A2547F2699875884BE967BD6772C3050DA273BE4EE405561BDEDAA4D50470DE8269D87C79491D8144E4A4749FDEC7A7697432197DD7C4D788F9A5608EF
REM REVISION: 3.0
REM GUID: 3C169DEF-40CA-48F9-AE63-F452E2196D45
REM DATE: 11\12\2026
REM DIR: FCD\ARM\batch\stm32_ard_dfu.bat

@REM Arduino STM32 boards with the Arduino (mbed) DFU bootloader, e.g. Giga R1 WiFi -
@REM program over USB.
@REM Calling parameters:
@REM "$(outdir)" "$(target)" ["load address" "runtime PID" "bootloader PID" "board name" [$(comport)]]
@REM   Defaults are the Giga R1 WiFi: 0x08040000, 0x0266, 0x0366.
@REM   The bootloader is accepted with either Arduino USB VID, 2341 or 35D1 (newer Opta units).
@REM
@REM Mirrors ArduinoCore-mbed platform.txt:
@REM   dfu-util --device 0x2341:<pid> -D <sketch>.bin -a0 --dfuse-address=<address>:leave
@REM The image must be linked at the load address (stm32h7_boot256k.ld for 0x08040000).
@REM
@REM Getting into the bootloader:
@REM  - If a COM port is given and it opens (an Arduino sketch is running), a 1200bps touch
@REM    resets the board into its bootloader, as the Arduino IDE does.
@REM  - Flowcode programs have no USB, so there is no COM port while one is running. Then the
@REM    board must be put into its bootloader by double-tapping RESET (green LED fades in and
@REM    out). The script waits up to 15 seconds for the bootloader to appear.

@SET MX_LOCATION=%~1
@SET MX_PROJECT=%~2
@SET MX_ADDR=%~3
@SET MX_PID_RUN=%~4
@SET MX_PID_DFU=%~5
@SET MX_BOARD=%~6
@SET MX_COM=%~7
@IF "%MX_ADDR%"=="" SET MX_ADDR=0x08040000
@IF "%MX_PID_RUN%"=="" SET MX_PID_RUN=0x0266
@IF "%MX_PID_DFU%"=="" SET MX_PID_DFU=0x0366
@IF "%MX_BOARD%"=="" SET MX_BOARD=Arduino Giga R1 WiFi
@SET MX_DFU=

@REM Prefer the dfu-util that the Arduino IDE installs, then PATH.
@FOR /D %%D IN ("%LOCALAPPDATA%\Arduino15\packages\arduino\tools\dfu-util\*") DO @IF EXIST "%%D\dfu-util.exe" SET MX_DFU="%%D\dfu-util.exe"
@IF NOT DEFINED MX_DFU (
    @WHERE dfu-util.exe >nul 2>&1 && SET MX_DFU=dfu-util.exe
)
@IF NOT DEFINED MX_DFU GOTO NoTool

@IF NOT EXIST "%MX_LOCATION%%MX_PROJECT%.bin" GOTO NoFile

@REM Already in the bootloader, or running a sketch with the DFU runtime interface?
@CALL :FindDfu
@IF %ERRORLEVEL% EQU 0 GOTO Program
@IF %ERRORLEVEL% EQU 2 GOTO NoDriver

@IF "%MX_COM%"=="" GOTO WaitDfu
@ECHO Resetting %MX_BOARD% on %MX_COM% into its bootloader (1200bps touch) ...
@powershell -NoProfile -NonInteractive -Command "try { $p = New-Object System.IO.Ports.SerialPort '%MX_COM%',1200; $p.Open(); $p.DtrEnable = $false; $p.Close() } catch { exit 1 }"
@IF %ERRORLEVEL% NEQ 0 ECHO   %MX_COM% is not available (a Flowcode program has no USB serial port) - skipped.

:WaitDfu
@ECHO Waiting for the %MX_BOARD% bootloader - if it does not appear, double-tap RESET now
@ECHO (the green LED fades in and out) ...
@SET /A MX_TRY=0
:WaitLoop
@CALL :FindDfu
@SET MX_RES=%ERRORLEVEL%
@IF %MX_RES% EQU 0 GOTO Program
@REM A just-enumerated bootloader cannot be opened until Windows has bound its driver: keep waiting
@SET /A MX_TRY+=1
@IF %MX_TRY% GEQ 15 IF %MX_RES% EQU 2 GOTO NoDriver
@IF %MX_TRY% GEQ 15 GOTO NoDevice
@ping -n 2 127.0.0.1 >nul
@GOTO WaitLoop

:Program
@ECHO Programming %MX_PROJECT%.bin to %MX_BOARD% at %MX_ADDR% via USB DFU ...
%MX_DFU% --device 0x2341:%MX_PID_RUN%,:%MX_PID_DFU% -a0 --dfuse-address=%MX_ADDR%:leave -D "%MX_LOCATION%%MX_PROJECT%.bin"
@IF %ERRORLEVEL% NEQ 0 GOTO Error

@ECHO Download successful!
@EXIT 0

:NoTool
@ECHO ERROR: dfu-util not found.
@ECHO   Install the "Arduino Mbed OS GIGA Boards" package in the Arduino IDE (provides dfu-util
@ECHO   and the USB driver), or put dfu-util.exe on the PATH.
@EXIT 1

:NoFile
@ECHO ERROR: %MX_LOCATION%%MX_PROJECT%.bin not found - compile first.
@EXIT 1

:NoDriver
@ECHO ERROR: The %MX_BOARD% bootloader is connected but Windows has no driver for its DFU
@ECHO   interface (dfu-util: LIBUSB_ERROR_NOT_FOUND). Install the "Arduino Mbed OS GIGA Boards"
@ECHO   package in the Arduino IDE Boards Manager and accept the driver prompt, then program again.
@EXIT 1

:NoDevice
@ECHO ERROR: %MX_BOARD% bootloader not found (USB 2341 or 35D1:%MX_PID_DFU:0x=%).
@ECHO   Double-tap RESET so the green LED fades in and out, then program again.
@ECHO   If it still is not found, install the board's USB driver with the "Arduino Mbed OS
@ECHO   GIGA Boards" package in the Arduino IDE.
@EXIT 1

:Error
@ECHO Error(s) in programming!
@EXIT 1

@REM Returns 0 if a matching Arduino DFU device (bootloader or runtime) is attached,
@REM 2 if one is attached but cannot be opened (no WinUSB driver), otherwise 1.
:FindDfu
@SET MX_DFU_LIST=%TEMP%\fc_dfu_list.txt
@%MX_DFU% -l >"%MX_DFU_LIST%" 2>&1
@findstr /I /L /C:"Found DFU: [2341:%MX_PID_DFU:0x=%]" /C:"Found DFU: [35d1:%MX_PID_DFU:0x=%]" /C:"Found Runtime: [2341:%MX_PID_RUN:0x=%]" "%MX_DFU_LIST%" >nul
@IF %ERRORLEVEL% EQU 0 EXIT /B 0
@findstr /I /L /C:"Cannot open DFU device 2341:%MX_PID_DFU:0x=%" /C:"Cannot open DFU device 35d1:%MX_PID_DFU:0x=%" /C:"Cannot open DFU device 2341:%MX_PID_RUN:0x=%" "%MX_DFU_LIST%" >nul
@IF %ERRORLEVEL% EQU 0 EXIT /B 2
@EXIT /B 1

