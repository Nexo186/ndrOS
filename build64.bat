@echo off
setlocal
set "MSYSTEM=UCRT64"
set "CHERE_INVOKING=1"
set "MSYS_BASH=C:\msys64\usr\bin\bash.exe"
set "PATH=C:\msys64\ucrt64\bin;C:\msys64\usr\bin;%PATH%"
if not exist "%MSYS_BASH%" (
  echo MSYS2 was not found at C:\msys64.
  echo Install MSYS2 and follow the setup in QUICKSTART.md.
  exit /b 1
)
cd /d "%~dp0"
"%MSYS_BASH%" -lc "./build64.sh"
exit /b %errorlevel%
