REM CRC: EA277D0C7EF9B4E537B79187D0BE7A25FA6080B4B01BE48BAF713429E4B69041072C26934F62BA2AD18E3139D88C14D7D52A5267262C133672476D09DF645E1305C640EF477B79E0C7881D2E5EEC9BD67EDBFB413D00296D3AF1F0FF2BEC01C840F95D75065804C8A9B11F738DF98E15338B9F36D3D4E3232C8434689A3D5088235D5D5B1E1DC78EA61C9B6250B0AF3D0E13E40D678CA9671783EC9BAE8885B1FA992E6D6917A04345078DFA8C627C4B5B1F7430C7AEBF8C91C9A8ACBD6A6CF33912C5479DAFCAEB2C3050DA273BE4EEFDA8C8A19580CEF6EE178E752206C35F19F8BC64F7FFEAA01970AB48E245A709734CC46D5AB08C67
REM REVISION: 2.0
REM GUID: 52FACCE2-D3BF-4A76-A83A-C45172D0FE4B
REM DATE: 02\12\2026
REM DIR: FCD\AVR\batchfiles\avrc_arduino.bat
@SET ComPort=%3
@SET BaudRate=%4

@REM -------------- AVRDUDE programmer --------------

@SET Fuse1=
@SET Fuse2=
@SET Fuse3=


@REM %6 is the flag to send fuse data instead of the program
@IF "%6"=="1" GOTO Config


:ProgFlash
@SET AVRDUDEcmd="%~dp0..\bin\avrdude.exe" -p %1 -P %ComPort% -b %BaudRate% -c %2 -U flash:w:%5
@SHIFT
@GOTO Send


:Config
@SET AVRDUDEcmd="%~dp0..\bin\avrdude.exe" -p %1 -P %ComPort% -b %BaudRate% -c %2

@REM %7 is the number of fuses present
@IF "%7"=="1" GOTO ConfigOneFuse


:ConfigThreeFuses
@IF NOT "%8"=="-1" SET Fuse1=-U hfuse:w:%8:m
@IF NOT "%9"=="-1" SET Fuse2=-U lfuse:w:%9:m
@SHIFT
@IF NOT "%9"=="-1" SET Fuse3=-U efuse:w:%9:m
@GOTO Send


:ConfigOneFuse
@IF NOT "%8"=="-1" SET Fuse1=-U fuse:w:%8:m
@SHIFT
@GOTO Send


:Send
@REM Now add any additional command line parameters here
@SHIFT
@SHIFT
@SHIFT
@SHIFT
@SHIFT
@SHIFT
@SHIFT
@SHIFT
@SHIFT
@SHIFT

@mode %ComPort%: baud=%BaudRate% parity=n data=8 stop=1 to=on xon=off odsr=off octs=off dtr=hs rts=off idsr=off

%AVRDUDEcmd% %Fuse1% %Fuse2% %Fuse3% %0 %1  %2  %3  %4  %5  %6  %7  %8  %9
@IF %ERRORLEVEL% NEQ 0 GOTO DUDEError
@GOTO End


:DUDEError
@ECHO.
@ECHO Error returned from [avrdude]
@EXIT %ERRORLEVEL%



:End
@ECHO.
@ECHO Programming successful!
@EXIT 0
