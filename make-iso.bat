@echo off
REM =========================================================
REM ndrOS Bootable ISO Creation Script for Windows
REM =========================================================
REM This script helps create the final ISO file from the
REM prepared ISO root directory

setlocal enabledelayedexpansion

echo.
echo =========================================================
echo   ndrOS Bootable ISO Creator
echo =========================================================
echo.

set ISO_ROOT=build\iso_root
set ISO_OUTPUT=build\ndros_bootable.iso
set WIM_CONTENT=build\wim_content

REM Copy kernel if it exists
if exist build\kernel.elf (
    echo [1/3] Copying kernel...
    copy build\kernel.elf %ISO_ROOT%\boot\ /Y >nul
    echo ✓ Kernel copied
) else (
    echo WARNING: build\kernel.elf not found
    echo  Please compile the kernel first with: bash build.sh
)

REM Copy system files to sources
echo [2/3] Copying system files...
if exist %WIM_CONTENT% (
    xcopy %WIM_CONTENT%\* %ISO_ROOT%\sources\ /E /Y /Q >nul
    echo ✓ System files copied
)

REM Verify structure
echo [3/3] Verifying ISO structure...
if exist %ISO_ROOT%\boot\grub\grub.cfg (
    echo ✓ GRUB configuration verified
) else (
    echo ERROR: GRUB configuration not found!
    exit /b 1
)

echo.
echo =========================================================
echo   ISO Structure Ready!
echo =========================================================
echo.
echo ISO Root: %ISO_ROOT%
echo.
echo Next: Use one of these tools to create the ISO file:
echo.
echo Option 1: Windows - OSForensics (Free)
echo   Download from: https://www.osforensics.com/
echo   1. Open OSForensics
echo   2. Tools → Create Forensic Image
echo   3. Source: %ISO_ROOT%
echo   4. Format: ISO
echo.
echo Option 2: Windows - CDBurnerXP (Free)
echo   Download from: https://cdburnerxp.se/
echo   1. Open CDBurnerXP
echo   2. Create New Data Disc
echo   3. Add folder: %ISO_ROOT%
echo   4. Write to ISO file
echo.
echo Option 3: Linux/WSL (Recommended)
echo   $ grub-mkrescue -o %ISO_OUTPUT% %ISO_ROOT%/
echo.
echo Option 4: macOS
echo   $ brew install grub
echo   $ grub-mkrescue -o %ISO_OUTPUT% %ISO_ROOT%/
echo.
echo Option 5: Online Tool
echo   Upload to: https://www.isomaker.com/ 
echo.
echo After creating the ISO:
echo   1. Save as: %ISO_OUTPUT%
echo   2. Boot in VirtualBox, VMware, or Hyper-V
echo   3. System will initialize automatically
echo.
echo =========================================================
echo.

REM Try to use available tools
where grub-mkrescue >nul 2>&1
if %ERRORLEVEL% equ 0 (
    echo Creating ISO with grub-mkrescue...
    grub-mkrescue -o %ISO_OUTPUT% %ISO_ROOT%
    if %ERRORLEVEL% equ 0 (
        echo.
        echo ✓ ISO file created successfully!
        echo Location: %ISO_OUTPUT%
        dir %ISO_OUTPUT%
    )
)

where osforensics >nul 2>&1
if %ERRORLEVEL% equ 0 (
    echo NOTE: OSForensics detected. You can also use it to create the ISO.
)

endlocal
pause
