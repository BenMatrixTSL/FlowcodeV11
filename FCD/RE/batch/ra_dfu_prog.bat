REM CRC: 1B8A31553071B640B15EDBAD63B810CBBA7646D5DFA8B79F1AE3BC4317A89A0157A8CAC07CFD62965C878686BD5CBEFFF6A4CCB7873802B223E4F4A1008A3591E1AAA3F9717AFC52EAF54DB39CA65553D40765EF942CB299A9B11F738DF98E15C5C2A0A974CA4ABCF7E9705FC84915471E19E56BE883F7AF4427107B53119498E9553163AD912CAB47CD774D8FC9AB0676489AA468CF8CC26E75454F76D2902E8FE07AD3ADF7320155AD02866B1D862F09CFF39750DA03682C3050DA273BE4EEED57A7976EFF71F21EEB5FA9E1F7FE41456C4A97BAC8C597
REM REVISION: 4.0
REM GUID: 3E0C5B8A-6F2D-4C71-9A54-1D7E2B90C4F6
REM DATE: 01\12\2026
REM DIR: FCD\RE\batch\ra_dfu_prog.bat
REM REVISION: 1.0
REM GUID: 3E0C5B8A-6F2D-4C71-9A54-1D7E2B90C4F6
REM DATE: 30\11\2026
REM DIR: FCD\RE\batch\ra_dfu_prog.bat

@REM Arduino RA4M1 boards with native USB (Uno R4 Minima, Nano R4) - program over
@REM USB using the Arduino DFU bootloader.
@REM Calling parameters:
@REM "$(outdir)" "$(target)" ["runtime PID" "bootloader PID" "board name"]
@REM   PIDs default to the Uno R4 Minima (0x0069 / 0x0369); Nano R4 = 0x0074 / 0x0374.
@REM
@REM Mirrors ArduinoCore-renesas platform.txt:
@REM   dfu-util --device 0x2341:<runtime PID>,:<bootloader PID> -D <sketch>.bin -a0 -Q
@REM The image must be linked at 0x4000 (ra4m1_boot.ld).
@REM Flowcode programs do not expose the Arduino DFU runtime interface, so the
@REM board must be put into its bootloader by double-tapping RESET (LED pulses).

@SET MX_LOCATION=%~1
@SET MX_PROJECT=%~2
@SET MX_PID_RUN=%~3
@SET MX_PID_DFU=%~4
@SET MX_BOARD=%~5
@IF "%MX_PID_RUN%"=="" SET MX_PID_RUN=0x0069
@IF "%MX_PID_DFU%"=="" SET MX_PID_DFU=0x0369
@IF "%MX_BOARD%"=="" SET MX_BOARD=Arduino Uno R4 Minima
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

@ECHO Programming %MX_PROJECT%.bin to %MX_BOARD% via USB DFU ...
@ECHO If no device is found, double-tap the RESET button and try again.
%MX_DFU% --device 0x2341:%MX_PID_RUN%,:%MX_PID_DFU% -a0 -D "%MX_LOCATION%%MX_PROJECT%.bin" %MX_DFU_EXTRA%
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


