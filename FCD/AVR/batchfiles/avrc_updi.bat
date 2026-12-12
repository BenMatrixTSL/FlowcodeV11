REM CRC: EA277D0C7EF9B4E537B79187D0BE7A25FA6080B4B01BE48BAF713429E4B69041072C26934F62BA2AD18E3139D88C14D76B07340F8E3BC827046B54EFCAB2961416B7C00C5C2A7C42ED1C6AE80F0EBC612BBB7B1CC80F12CBA9B11F738DF98E15B530FAE5B7DB58CB562DF2D2696F666ED58F798FE15351088225E5BB1B48A40D066E6C49DA313168350E9E90008C6C75449275524C6C72D726C4A5BF9F49204ED16BB0AA6F7744B798EDB37F340D42E1E75D7E3463DAB7A42C3050DA273BE4EEE5DAC86596B8666CE647F19D059DB48E6F7F19CB8A771DE835929AA8E37C906168E257DA63DC3B7B
REM REVISION: 1.0
REM GUID: DD9DD894-97BE-41F5-B649-7A8C89D4AE97
REM DATE: 11\12\2026
REM DIR: FCD\AVR\batchfiles\avrc_updi.bat
@REM megaAVR 0-series (ATmega4809 etc.) - program over UPDI with avrdude.
@REM params = "$(compileravr)" $(chipalt) <programmer> $(comport) <baud> "$(outdir)$(target).hex" [extra avrdude options]
@REM
@REM <programmer>  jtag2updi  : Arduino Nano Every (the on-board SAMD11 bridge). Pass -r so this script opens the
@REM                            port at 1200 baud first, which switches the bridge into UPDI mode (done here with
@REM                            MODE because this avrdude build has no libserialport for its own -r option).
@REM               serialupdi : USB-serial adapter with a resistor from TX to UPDI.
@REM Extra options go straight to avrdude, e.g. -r -Ufuse2:w:0x01:m -Ufuse5:w:0xC9:m -Ufuse8:w:0x00:m
@REM The chip is erased before programming (UPDI flash cannot be rewritten without an erase).

@SET MX_COMPILER=%~1
@SET MX_CHIPALT=%~2
@SET MX_PROG=%~3
@SET MX_PORT=%~4
@SET MX_BAUD=%~5
@SET MX_HEXPATH=%~dp6
@SET MX_HEXNAME=%~nx6

@IF NOT EXIST "%MX_HEXPATH%%MX_HEXNAME%" GOTO NoFile

@SET MX_EXTRA=
@SET MX_TOUCH=0
@SHIFT
@SHIFT
@SHIFT
@SHIFT
@SHIFT
@SHIFT

:Extra
@IF "%~1"=="" GOTO Run
@IF /I "%~1"=="-r" (SET MX_TOUCH=1) ELSE (SET MX_EXTRA=%MX_EXTRA% %1)
@SHIFT
@GOTO Extra

:Run
@IF %MX_TOUCH% EQU 0 GOTO Prog
@REM 1200 baud touch: open the port at 1200 baud with DTR off, then give the bridge time to switch over
@mode %MX_PORT%: baud=1200 parity=n data=8 stop=1 dtr=off >nul
@IF %ERRORLEVEL% NEQ 0 GOTO NoPort
@ping -n 2 127.0.0.1 >nul

:Prog
@REM Run from the output folder so the -U file name has no drive letter colon in it
@PUSHD "%MX_HEXPATH%"
"%MX_COMPILER%bin\avrdude.exe" -p %MX_CHIPALT% -c %MX_PROG% -P %MX_PORT% -b %MX_BAUD% -e -D "-Uflash:w:%MX_HEXNAME%:i"%MX_EXTRA%
@IF %ERRORLEVEL% NEQ 0 GOTO DUDEError
@GOTO End

:NoPort
@ECHO ERROR: could not open %MX_PORT% - check the board is plugged in and the COM port is set.
@EXIT 1

:NoFile
@ECHO ERROR: %MX_HEXPATH%%MX_HEXNAME% not found - compile first.
@EXIT 1

:DUDEError
@POPD
@ECHO.
@ECHO Error returned from [avrdude]: check the COM port is the board / UPDI adapter.
@EXIT 1

:End
@POPD
@ECHO.
@ECHO Programming successful!
@EXIT 0
