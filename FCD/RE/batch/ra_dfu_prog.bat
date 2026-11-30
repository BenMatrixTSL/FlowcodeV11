REM REVISION: 1.0
REM GUID: 3E0C5B8A-6F2D-4C71-9A54-1D7E2B90C4F6
REM DATE: 30\11\2026
REM DIR: FCD\RE\batch\ra_dfu_prog.bat

@REM Arduino Uno R4 Minima - program over native USB using the Arduino DFU bootloader.
@REM Calling parameters:
@REM "$(outdir)" "$(target)"
@REM
@REM Mirrors ArduinoCore-renesas platform.txt:
@REM   dfu-util --device 0x2341:0x0069,:0x0369 -D <sketch>.bin -a0 -Q
@REM The image must be linked at 0x4000 (ra4m1_boot.ld).
@REM Flowcode programs do not expose the Arduino DFU runtime interface, so the
@REM board must be put into its bootloader by double-tapping RESET (LED pulses).

@SET MX_LOCATION=%~1
@SET MX_PROJECT=%~2
@SET MX_DFU=
@SET MX_DFU_EXTRA=

@REM Prefer the dfu-util that the Arduino IDE installs (supports -Q), then PATH.
@FOR /D %%D IN ("%LOCALAPPDATA%\Arduino15\packages\arduino\tools\dfu-util\*") DO @IF EXIST "%%D\dfu-util.exe" SET MX_DFU="%%D\dfu-util.exe"
@IF DEFINED MX_DFU SET MX_DFU_EXTRA=-Q
@IF NOT DEFINED MX_DFU (
    @WHERE dfu-util.exe >nul 2>&1 && SET MX_DFU=dfu-util.exe
)
@IF NOT DEFINED MX_DFU GOTO NoTool

@IF NOT EXIST "%MX_LOCATION%%MX_PROJECT%.bin" GOTO NoFile

@ECHO Programming %MX_PROJECT%.bin to Arduino Uno R4 Minima via USB DFU ...
@ECHO If no device is found, double-tap the RESET button and try again.
%MX_DFU% --device 0x2341:0x0069,:0x0369 -a0 -D "%MX_LOCATION%%MX_PROJECT%.bin" %MX_DFU_EXTRA%
@IF %ERRORLEVEL% NEQ 0 GOTO Error

@ECHO Download successful!
@EXIT 0

:NoTool
@ECHO ERROR: dfu-util not found.
@ECHO   Install the "Arduino UNO R4 Boards" package in the Arduino IDE (provides dfu-util),
@ECHO   or put dfu-util.exe on the PATH.
@EXIT 1

:NoFile
@ECHO ERROR: %MX_LOCATION%%MX_PROJECT%.bin not found - compile first.
@EXIT 1

:Error
@ECHO Error(s) in programming!
@EXIT 1
