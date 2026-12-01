REM CRC: 1B8A31553071B640B15EDBAD63B810CBBA7646D5DFA8B79F1AE3BC4317A89A0194D85900821725C7932AE90F43299DFE4ACACED02C13B4AC3809EC856F905CF4E1AAA3F9717AFC52EAF54DB39CA65553D40765EF942CB299A9B11F738DF98E15E2741B323F5E0CA5FF2462DF7CAB3B8B5892C46362A6230F5F4A691BC93073DD4291A3E39C1D6EAD02880767D884446168F8AF056FE99781F7D2CEF52D781B9CE84C3B673F645382097C9F3843348E675CC6A8630BBC99212C3050DA273BE4EEF8809E5E59A386DD70D7C9C96B67F8863824D0D4CF1FBCA33B2CD482BC0EE54D2A52B2CE0373A37B
REM REVISION: 4.0
REM GUID: 9B4D2E71-0C8F-4A35-B6E2-7F15A3D8C902
REM DATE: 01\12\2026
REM DIR: FCD\RE\batch\ra_bossac_prog.bat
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
@SET MX_BOSSAC_VER=

@REM 1. The copy bundled with Flowcode (FCD\RE\tools\bossac, 1.9.1-arduino5 - see README.txt there).
@REM The update system only carries text files, so bossac.exe ships as base64 in
@REM bossac_exe.txt and is decoded here on first use - into tools\bossac if that is
@REM writable, otherwise into the user's local app data.
@SET MX_BOSSAC_DIR=%~dp0..\tools\bossac
@SET MX_BOSSAC_USR=%LOCALAPPDATA%\MatrixTSL\FlowcodeV11\bossac
@SET MX_BOSSAC_SHA=4efa0e974ac7f5f218f118ef3b0770e9bcaaed0e298e7af26a3aae9c3a77c593
@IF EXIST "%MX_BOSSAC_DIR%\bossac.exe" GOTO UseBundled
@IF EXIST "%MX_BOSSAC_USR%\bossac.exe" GOTO UseUser
@IF NOT EXIST "%MX_BOSSAC_DIR%\bossac_exe.txt" GOTO NotBundled
@ECHO Unpacking bossac.exe (first use) ...
@CALL :Unpack "%MX_BOSSAC_DIR%"
@IF %ERRORLEVEL% EQU 0 GOTO UseBundled
@IF %ERRORLEVEL% EQU 2 GOTO BadPack
@CALL :Unpack "%MX_BOSSAC_USR%"
@IF %ERRORLEVEL% EQU 0 (
    @COPY /Y "%MX_BOSSAC_DIR%\LICENSE.txt" "%MX_BOSSAC_USR%\" >nul 2>&1
    GOTO UseUser
)
@ECHO WARNING: could not write bossac.exe to %MX_BOSSAC_DIR% or %MX_BOSSAC_USR%.
@GOTO NotBundled
:BadPack
@ECHO WARNING: %MX_BOSSAC_DIR%\bossac_exe.txt is damaged (SHA-256 mismatch) - not used.
@GOTO NotBundled
:UseBundled
@SET MX_BOSSAC="%MX_BOSSAC_DIR%\bossac.exe"
@GOTO HaveTool
:UseUser
@SET MX_BOSSAC="%MX_BOSSAC_USR%\bossac.exe"
@GOTO HaveTool
:NotBundled

@REM 2. An Arduino IDE install. Only bossac 1.9.1-arduino5 or later understands the
@REM UNO R4 WiFi bootloader, and other Arduino cores install older versions alongside
@REM it, so take the newest folder (FOR /D runs in name order).
@FOR /D %%D IN ("%LOCALAPPDATA%\Arduino15\packages\arduino\tools\bossac\*") DO @IF EXIST "%%D\bossac.exe" (
    SET MX_BOSSAC="%%D\bossac.exe"
    SET MX_BOSSAC_VER=%%~nxD
)
@IF DEFINED MX_BOSSAC (
    @ECHO %MX_BOSSAC_VER%| findstr /R /C:"1\.9\.1-arduino[5-9]" /C:"1\.9\.1-arduino[1-9][0-9]" /C:"^[2-9]\." /C:"^1\.[1-9][0-9]\." >nul
    @IF ERRORLEVEL 1 GOTO TooOld
)
@REM 3. Anything on the PATH
@IF NOT DEFINED MX_BOSSAC (
    @WHERE bossac.exe >nul 2>&1 && SET MX_BOSSAC=bossac.exe
)
@IF NOT DEFINED MX_BOSSAC GOTO NoTool

:HaveTool

@IF "%MX_COM%"=="" GOTO NoPort
@IF NOT EXIST "%MX_LOCATION%%MX_PROJECT%.bin" GOTO NoFile

@ECHO Resetting Arduino Uno R4 WiFi on %MX_COM% into its bootloader (1200bps touch) ...
@powershell -NoProfile -Command "try { $p = New-Object System.IO.Ports.SerialPort '%MX_COM%',1200; $p.Open(); $p.DtrEnable = $false; $p.Close() } catch { exit 1 }"
@IF %ERRORLEVEL% NEQ 0 GOTO PortBusy
@ping -n 2 127.0.0.1 >nul

@REM The ESP32-S3 bridge only passes data while DTR is asserted. bossac does not set
@REM DTR on Windows - it keeps whatever the driver last had (GetCommState/SetCommState),
@REM and the touch above left it off. Leave the port at 230400 baud with DTR on.
@mode %MX_COM%: BAUD=230400 DTR=ON >nul
@IF %ERRORLEVEL% NEQ 0 GOTO PortBusy

@ECHO Programming %MX_PROJECT%.bin ...
%MX_BOSSAC% --port=%MX_COM% -U -e -w "%MX_LOCATION%%MX_PROJECT%.bin" -R
@IF %ERRORLEVEL% NEQ 0 GOTO Error

@ECHO Download successful!
@EXIT 0

:NoTool
@ECHO ERROR: bossac not found.
@ECHO   Flowcode's own copy should be in %~dp0..\tools\bossac - reinstall Flowcode to restore it,
@ECHO   or install the "Arduino UNO R4 Boards" package in the Arduino IDE, or put bossac.exe on the PATH.
@EXIT 1

:TooOld
@ECHO ERROR: bossac %MX_BOSSAC_VER% is too old for the Arduino UNO R4 WiFi (needs 1.9.1-arduino5 or later).
@ECHO   In the Arduino IDE open Boards Manager and install "Arduino UNO R4 Boards";
@ECHO   it adds bossac 1.9.1-arduino6, which this script then uses automatically.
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

@REM Decode %MX_BOSSAC_DIR%\bossac_exe.txt into %1\bossac.exe.
@REM The hash is checked in memory before anything is written.
@REM Returns 0 = done, 1 = could not write, 2 = bad or missing data.
:Unpack
@SET MX_UNPACK_DST=%~1
@powershell -NoProfile -NonInteractive -Command "try { $l = [IO.File]::ReadAllLines($env:MX_BOSSAC_DIR + '\bossac_exe.txt'); $on = $false; $s = New-Object Text.StringBuilder; foreach ($x in $l) { $x = $x.Trim(); if ($x -eq '-----BEGIN BOSSAC.EXE-----') { $on = $true } elseif ($x -eq '-----END BOSSAC.EXE-----') { break } elseif ($on) { [void]$s.Append($x) } }; $d = [Convert]::FromBase64String($s.ToString()); $h = [BitConverter]::ToString((New-Object Security.Cryptography.SHA256Managed).ComputeHash($d)).Replace('-','').ToLower(); if ($h -ne $env:MX_BOSSAC_SHA) { exit 2 } } catch { exit 2 }; try { [void][IO.Directory]::CreateDirectory($env:MX_UNPACK_DST); $f = $env:MX_UNPACK_DST + '\bossac.exe'; [IO.File]::WriteAllBytes($f + '.tmp', $d); Move-Item -LiteralPath ($f + '.tmp') -Destination $f -Force; exit 0 } catch { exit 1 }"
@EXIT /B %ERRORLEVEL%


