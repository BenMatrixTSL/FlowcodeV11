REM CRC: EA277D0C7EF9B4E537B79187D0BE7A25FA6080B4B01BE48BAF713429E4B69041072C26934F62BA2AD18E3139D88C14D7A365128DEB0F0CEA96C3A1489EC8192A9EB844ABB6A03D08E2342A29D677FAA216B7C00C5C2A7C42ED1C6AE80F0EBC612BBB7B1CC80F12CBA9B11F738DF98E1541AC48D33DD2DFCED224D125D153EC52F9C42ABCABBB1E32745E22D5EC86F0A673EB88B8A4268B162B82ADFBD47C805DD079B1113CF5341B83AC3E78194BF81281A57ED4D8FECAA2C94C84D789641DE8BDAFECDFB28FBDF12C3050DA273BE4EEEF64FBBF8300DEDD2F2BC26221529C60454C490FF1EF9B842FFEDCC693330B04B4FCFC5DE34EB9BE
REM REVISION: 1.0
REM GUID: 25D07920-EE18-45A3-BB83-0869D4B14566
REM DATE: 11\12\2026
REM DIR: FCD\AVR\batchfiles\avrc_gemma.bat
@REM Arduino Gemma (ATtiny85) - program over USB through the Gemma bootloader.
@REM params = "$(compileravr)" $(chipalt) "$(outdir)$(target).hex"
@REM
@REM The bootloader speaks the USBtiny protocol as USB 2341:0C9F (avrdude programmer arduino_gemma).
@REM It only runs for about 10 seconds after RESET is pressed (the red LED pulses), so this script
@REM keeps trying for about 10 seconds. It writes the flash only: the fuses cannot be changed this way.
@REM Windows needs the Gemma driver, installed with the "Arduino AVR Boards" package in the Arduino IDE.

@SET MX_COMPILER=%~1
@SET MX_CHIPALT=%~2
@SET MX_HEXPATH=%~dp3
@SET MX_HEXNAME=%~nx3

@IF NOT EXIST "%MX_HEXPATH%%MX_HEXNAME%" GOTO NoFile

@REM Run from the output folder so the -U file name has no drive letter colon in it
@PUSHD "%MX_HEXPATH%"
@SET /A MX_TRY=0

:Retry
"%MX_COMPILER%bin\avrdude.exe" -p %MX_CHIPALT% -c arduino_gemma -P usb "-Uflash:w:%MX_HEXNAME%:i"
@IF %ERRORLEVEL% EQU 0 GOTO End
@SET /A MX_TRY+=1
@IF %MX_TRY% GEQ 10 GOTO DUDEError
@IF %MX_TRY% EQU 1 ECHO.
@IF %MX_TRY% EQU 1 ECHO Gemma bootloader not found - press RESET on the Gemma (the red LED pulses) ...
@ping -n 2 127.0.0.1 >nul
@GOTO Retry

:NoFile
@ECHO ERROR: %MX_HEXPATH%%MX_HEXNAME% not found - compile first.
@EXIT 1

:DUDEError
@POPD
@ECHO.
@ECHO Error returned from [avrdude]: press RESET on the Gemma just before programming
@ECHO (the red LED pulses for about 10 seconds), and check the Gemma USB driver is installed.
@EXIT 1

:End
@POPD
@ECHO.
@ECHO Programming successful!
@EXIT 0
