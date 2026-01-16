echo off

setlocal

pushd %~dp0
cd %~dp0


rem Path to the working folder
set WORK_PATH=%1
rem Project name
set PROJECT_NAME=%2

rem Go into srecord folder
cd ..\tools\srecord

rem Create hex from elf
arm-none-eabi-objcopy --gap-fill 0xFF -O ihex  %WORK_PATH%\%PROJECT_NAME%.elf %WORK_PATH%\%PROJECT_NAME%_org.hex

REM Calculate crc32
srec_cat.exe %WORK_PATH%\%PROJECT_NAME%_org.hex -Intel -bit-reverse -crc32-b-e 0x100000 -crop 0x100000 0x100004 -NOT -bit-reverse -offset -0x100000 -o %WORK_PATH%\checksum.bin -binary

rem Add CRC
srec_cat.exe %WORK_PATH%\%PROJECT_NAME%_org.hex -intel %WORK_PATH%\checksum.bin -binary -offset -maximum-addr %WORK_PATH%\%PROJECT_NAME%_org.hex -intel -o %WORK_PATH%\%PROJECT_NAME%.hex -intel
 
rem Create binary
srec_cat.exe %WORK_PATH%\%PROJECT_NAME%.hex -Intel -offset - -minimum-addr %WORK_PATH%\%PROJECT_NAME%.hex -intel -o %WORK_PATH%\%PROJECT_NAME%.bin -binary

rem Cleanup
del /f /q "%WORK_PATH%\checksum.bin"

endlocal
rem return to start folder
popd