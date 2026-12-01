# CRC: C554D8343A73613B0C67ABB237CAA607289A4C638D37E39AD7034F02F9E377CD501ADA2DA7871B4BBC767A6666ADA9028F6DA351B1A33877CA780061AA586BE7E1AAA3F9717AFC52EAF54DB39CA65553D40765EF942CB299A9B11F738DF98E158F4D632319DEFAF7E52C79456EFBB4C2AE4DD58041ECC4F88CAE2D101B777113D989B5BDE19B039B7AB26527A01DD4FE69541AC52764118B639778B73AD3D12BE0DF007EABAFFBA5181046DCCB8175F52CFFC804F3C70035B336624570959261A60A99DE2EA3ECAECA09B60BBD77A9F83FD1B13758B9C440F0B9F6FEC6D77E3F44FB7D5555DAC58F
# REVISION: 4.0
# GUID: B3244315-5683-4F8E-A7A7-46536671D6F3
# DATE: 01\12\2026
# DIR: FCD\RE\tools\bossac\README.txt
bossac - BOSSA (Basic Open Source SAM-BA Application), Arduino build
=====================================================================

Used by FCD\RE\batch\ra_bossac_prog.bat to program the Arduino UNO R4 WiFi
without needing the Arduino IDE. The R4 WiFi's ESP32-S3 USB bridge resets the
RA4M1 into its bootloader on a 1200 baud "touch"; bossac then uploads over the
same COM port (Windows' built-in USB serial driver, no extra driver needed).

Version     : 1.9.1-arduino5 (reports "1.9.1-arduino2-3-g37600d1")
              Arduino BOSSA commit 37600d1 (2023-03-08). Adds the 230400 baud
              and relaxed WritePage timeout needed by the UNO R4 WiFi; older
              builds such as 1.9.1-arduino2 cannot program it.
Source code : https://github.com/arduino/BOSSA  (fork of https://github.com/shumatech/BOSSA)
Download    : https://downloads.arduino.cc/tools/bossac-1.9.1-arduino5-windows.tar.gz
              archive SHA-256 99e1982cf29600152e1c89b3389c1b4ce853201491ed52a12b4a327200cc6af0
              (matches Arduino's package_index.json entry for bossac 1.9.1-arduino5)
bossac.exe  : SHA-256 4efa0e974ac7f5f218f118ef3b0770e9bcaaed0e298e7af26a3aae9c3a77c593
Licence     : BSD 3-Clause, Copyright (c) 2011-2016 ShumaTech - see LICENSE.txt,
              which must be distributed with bossac.exe.

Distribution: the Flowcode update system only carries text files, so bossac.exe
is shipped as base64 in bossac_exe.txt (unchanged bytes, ~5.3 MB). On first use
ra_bossac_prog.bat decodes it with PowerShell, checks the SHA-256 above before
writing anything, and saves bossac.exe here - or, if this folder is not
writable, in %LOCALAPPDATA%\MatrixTSL\FlowcodeV11\bossac (with LICENSE.txt).
A damaged bossac_exe.txt is reported and never run.

To ship a new bossac: replace the base64 block in bossac_exe.txt, update the
SHA-256 here, in bossac_exe.txt and MX_BOSSAC_SHA in ra_bossac_prog.bat, and
note that existing users keep their already-unpacked bossac.exe unless it is
deleted (the script only unpacks when no bossac.exe is found).


