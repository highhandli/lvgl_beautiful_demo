@echo off
set "MSYSTEM="
set "MINGW_PREFIX="
call "H:\esp\v5.5.4\esp-idf\export.bat" >nul 2>&1
cd /d "%~dp0"
idf.py build > "C:\Users\ADMINI~1\AppData\Local\Temp\fwbuild_r1024_cockpit-vehicle.log" 2>&1
exit /b %errorlevel%
