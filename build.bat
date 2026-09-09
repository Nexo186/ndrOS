@echo off
REM ndrOS Build Script for Windows
REM Compiles the OS and creates WIM/ISO images

setlocal enabledelayedexpansion

echo ================================
echo   ndrOS Build System (Windows)
echo ================================
echo.

set BUILD_DIR=build
set DIST_DIR=dist
set WIM_FILE=%BUILD_DIR%\ndros.wim
set ISO_FILE=%BUILD_DIR%\ndros.iso

REM Create directories
if not exist %BUILD_DIR% mkdir %BUILD_DIR%
if not exist %DIST_DIR% mkdir %DIST_DIR%

echo [1/5] Cleaning previous builds...
if exist %BUILD_DIR% rmdir /s /q %BUILD_DIR%
mkdir %BUILD_DIR%

echo [2/5] Assembling bootloader...
REM Using NASM for assembly (must be installed)
nasm -f elf -o %BUILD_DIR%\bootloader.o boot\bootloader.asm
if errorlevel 1 (
    echo Error: NASM not found. Install it from https://www.nasm.us
    exit /b 1
)

nasm -f elf -o %BUILD_DIR%\stage2.o boot\stage2.asm

echo [3/5] Kernel compilation preparation...
echo.
echo Build preparation complete. To fully compile:
echo.
echo Requirements:
echo   - GCC (MinGW or MSVC)
echo   - NASM assembler
echo   - wimlib (for WIM creation)
echo   - GRUB tools (for ISO creation)
echo.
echo Run on Linux/WSL for full compilation:
echo   bash build.sh
echo.
echo Or use individual compilers:
echo   gcc -Wall -fno-builtin -nostdinc -m32 -c kernel\kernel.c
echo.

echo [4/5] Creating directory structure for WIM...
if not exist %BUILD_DIR%\wim_root mkdir %BUILD_DIR%\wim_root
if not exist %BUILD_DIR%\wim_root\boot mkdir %BUILD_DIR%\wim_root\boot
if not exist %BUILD_DIR%\wim_root\kernel mkdir %BUILD_DIR%\wim_root\kernel
if not exist %BUILD_DIR%\wim_root\drivers mkdir %BUILD_DIR%\wim_root\drivers
if not exist %BUILD_DIR%\wim_root\bin mkdir %BUILD_DIR%\wim_root\bin
if not exist %BUILD_DIR%\wim_root\etc mkdir %BUILD_DIR%\wim_root\etc

echo [5/5] WIM Creation Instructions...
echo.
echo To create a WIM file on Windows:
echo   1. Download wimlib: https://wimlib.sourceforge.io/
echo   2. Install wimlib tools
echo   3. Run: wimlib-imagex capture build\wim_root ndros.wim "ndrOS" --compress=maximum
echo.

echo ================================
echo   Build Preparation Complete!
echo ================================
echo.
echo For full OS compilation:
echo   1. Use Windows Subsystem for Linux (WSL)
echo   2. Install build-essential, nasm, wimtools
echo   3. Run: bash build.sh
echo.

endlocal
