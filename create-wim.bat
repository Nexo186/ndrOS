@echo off
REM ndrOS WIM/ISO Creation Script for Windows
REM Creates bootable Windows Imaging Format (WIM) file for VM deployment

REM This script prepares the ndrOS system for deployment to virtual machines

setlocal enabledelayedexpansion

echo.
echo ================================
echo     ndrOS WIM Creator
echo ================================
echo.

set BUILD_DIR=build
set WIM_SOURCE=%BUILD_DIR%\wim_content
set WIM_FILE=%BUILD_DIR%\ndros.wim
set ISO_FILE=%BUILD_DIR%\ndros_bootable.iso

REM Check for build artifacts
if not exist %BUILD_DIR% (
    echo ERROR: Build directory not found!
    echo Please run build.bat first to prepare the OS files.
    exit /b 1
)

echo [1/3] Preparing WIM content structure...
if exist %WIM_SOURCE% rmdir /s /q %WIM_SOURCE%
mkdir %WIM_SOURCE%

mkdir %WIM_SOURCE%\boot
mkdir %WIM_SOURCE%\kernel
mkdir %WIM_SOURCE%\drivers
mkdir %WIM_SOURCE%\bin
mkdir %WIM_SOURCE%\etc
mkdir %WIM_SOURCE%\gui
mkdir %WIM_SOURCE%\fs
mkdir %WIM_SOURCE%\sources

REM Copy source files to WIM content directory
echo Copying system files...
xcopy boot\*.asm %WIM_SOURCE%\boot\ /Y /Q 2>nul
xcopy kernel\*.* %WIM_SOURCE%\kernel\ /Y /Q 2>nul
xcopy drivers\*.* %WIM_SOURCE%\drivers\ /Y /Q 2>nul
xcopy bin\*.* %WIM_SOURCE%\bin\ /Y /Q 2>nul
copy etc\config.ini %WIM_SOURCE%\etc\ /Y 2>nul
xcopy gui\*.* %WIM_SOURCE%\gui\ /Y /Q 2>nul
xcopy fs\*.* %WIM_SOURCE%\fs\ /Y /Q 2>nul

REM Copy Makefile and build scripts
copy Makefile %WIM_SOURCE%\ /Y 2>nul
copy build.bat %WIM_SOURCE%\ /Y 2>nul
copy *.md %WIM_SOURCE%\ /Y 2>nul

REM Create boot information files
echo [2/3] Creating system documentation...

(
echo ndrOS - Operating System
echo.
echo Version: 1.0.0
echo Architecture: x86-32 bit
echo.
echo This WIM contains a complete ndrOS kernel and system files.
echo.
echo Components included:
echo - Bootloader (Stage 1 and 2^)
echo - Kernel with memory management
echo - Device drivers (VBE, Disk, Keyboard, Timer^)
echo - GUI framework and window manager  
echo - Shell and command interpreter
echo - File system implementation
echo - System configuration
echo.
echo Deployment Instructions:
echo 1. Extract WIM file to bootable media
echo 2. Mount in virtual machine
echo 3. Boot from the device
echo 4. System will initialize automatically
echo.
echo For more information, see README.md
) > %WIM_SOURCE%\ABOUT.txt

REM Create configuration manifest
(
echo ^<?xml version="1.0" encoding="utf-8"?^>
echo ^<ndrOS^>
echo   ^<version^>1.0.0^</version^>
echo   ^<name^>ndrOS Operating System^</name^>
echo   ^<architecture^>x86-32^</architecture^>
echo   ^<builddate^>%DATE% %TIME%^</builddate^>
echo   ^<components^>
echo     ^<bootloader^>
echo       ^<stage1^>bootloader.asm^</stage1^>
echo       ^<stage2^>stage2.asm^</stage2^>
echo     ^</bootloader^>
echo     ^<kernel^>
echo       ^<file^>kernel.c^</file^>
echo       ^<memory^>enabled^</memory^>
echo       ^<interrupts^>enabled^</interrupts^>
echo     ^</kernel^>
echo     ^<drivers^>
echo       ^<vbe^>graphics^</vbe^>
echo       ^<disk^>storage^</disk^>
echo       ^<keyboard^>input^</keyboard^>
echo       ^<timer^>system^</timer^>
echo     ^</drivers^>
echo     ^<gui^>
echo       ^<windowmanager^>yes^</windowmanager^>
echo       ^<theme^>default^</theme^>
echo     ^</gui^>
echo   ^</components^>
echo ^</ndrOS^>
) > %WIM_SOURCE%\manifest.xml

echo [3/3] WIM Image Preparation Complete
echo.

echo ========================================
echo   WIM Source Ready!
echo ========================================
echo.
echo Location: %WIM_SOURCE%
echo.
echo Next Steps:
echo.
echo Option 1: Create WIM file using wimlib-imagex
echo   wimlib-imagex capture %WIM_SOURCE% %WIM_FILE% "ndrOS" --compress=maximum
echo.
echo Option 2: Create WIM on Windows with wimlib
echo   Download: https://wimlib.sourceforge.io/
echo   Run setup and use wimlib CLI tools
echo.
echo Option 3: Create ISO from WIM
echo   Use OSforge or WIM2ISO converter
echo   Or on Linux/WSL:
echo     grub-mkrescue -o %ISO_FILE% %WIM_SOURCE%/
echo.

REM Check if wimlib tools are installed
where wimlib-imagex >nul 2>&1
if %ERRORLEVEL% equ 0 (
    echo.
    echo [4/3] Creating WIM file with wimlib...
    wimlib-imagex capture %WIM_SOURCE% %WIM_FILE% "ndrOS" --compress=maximum
    
    if %ERRORLEVEL% equ 0 (
        echo.
        echo ✓ WIM file created successfully!
        echo Location: %WIM_FILE%
        echo.
    ) else (
        echo ERROR: WIM creation failed
    )
) else (
    echo.
    echo Note: wimlib-imagex not found in PATH
    echo You can still create WIM manually using wimlib GUI or command line
)

endlocal
pause
