REM REVISION: 1.0
REM GUID: 9B4D2E71-0C8F-4A35-B6E2-7F15A3D8C902
REM DATE: 30\11\2026
REM DIR: FCD\RE\batch\ra_bossac_prog.bat

@REM Arduino Uno R4 WiFi - program the RA4M1 through the on-board ESP32-S3 USB bridge.
@REM Calling parameters:
@REM "$(outdir)" "$(target)" $(comport)
@REM
@REM Mirrors ArduinoCore-renesas (unor4wifi): 1200bps touch, then
@REM   bossac --port=<COMx> -U -e -w <sketch>.bin -R
@REM The bridge keeps the same COM port, so no port re-discovery is needed.
@REM The image must be linked at 0x4000 (ra4m1_boot.ld).

@SET MX_LOCATION=%~1
@SET MX_PROJECT=%~2
@SET MX_COM=%~3
@SET MX_BOSSAC=

@FOR /D %%D IN ("%LOCALAPPDATA%\Arduino15\packages\arduino\tools\bossac\*") DO @IF EXIST "%%D\bossac.exe" SET MX_BOSSAC="%%D\bossac.exe"
@IF NOT DEFINED MX_BOSSAC (
    @WHERE bossac.exe >nul 2>&1 && SET MX_BOSSAC=bossac.exe
)
@IF NOT DEFINED MX_BOSSAC GOTO NoTool

@IF "%MX_COM%"=="" GOTO NoPort
@IF NOT EXIST "%MX_LOCATION%%MX_PROJECT%.bin" GOTO NoFile

@ECHO Resetting Arduino Uno R4 WiFi on %MX_COM% into its bootloader (1200bps touch) ...
@powershell -NoProfile -Command "try { $p = New-Object System.IO.Ports.SerialPort '%MX_COM%',1200; $p.Open(); $p.DtrEnable = $false; $p.Close() } catch { exit 1 }"
@IF %ERRORLEVEL% NEQ 0 GOTO PortBusy
@ping -n 3 127.0.0.1 >nul

@ECHO Programming %MX_PROJECT%.bin ...
%MX_BOSSAC% --port=%MX_COM% -U -e -w "%MX_LOCATION%%MX_PROJECT%.bin" -R
@IF %ERRORLEVEL% NEQ 0 GOTO Error

@ECHO Download successful!
@EXIT 0

:NoTool
@ECHO ERROR: bossac not found.
@ECHO   Install the "Arduino UNO R4 Boards" package in the Arduino IDE (provides bossac),
@ECHO   or put bossac.exe on the PATH.
@EXIT 1

:NoPort
@ECHO ERROR: No COM port selected. Choose the board's COM port in Flowcode's programmer settings.
@EXIT 1

:PortBusy
@ECHO ERROR: Could not open %MX_COM%. Close any serial monitor using the port and try again.
@EXIT 1

:NoFile
@ECHO ERROR: %MX_LOCATION%%MX_PROJECT%.bin not found - compile first.
@EXIT 1

:Error
@ECHO Error(s) in programming!
@EXIT 1
