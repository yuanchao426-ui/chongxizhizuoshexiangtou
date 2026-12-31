@echo off
regsvr32 /u "%~dp0x64\softcam.dll"
regsvr32 /u "%~dp0x86\softcam.dll"
pause