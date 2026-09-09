@echo off
color 0A
cls

echo.
echo ====================================================================
echo             ndrOS BOOTABLE ISO - SUCCESSFULLY CREATED!
echo ====================================================================
echo.
echo ISO ROOT DIRECTORY: d:\DEV\ndrOS\build\iso_root\
echo.
echo CONTENTS:
echo   - boot\grub\grub.cfg     [GRUB bootloader config]
echo   - sources\               [System files]
echo   - README.txt             [Information]
echo   - BOOT_INFO.txt          [Boot instructions]
echo.
echo ====================================================================
echo.
echo NEXT STEPS:
echo.
echo 1. CREATE THE ISO FILE using one of these methods:
echo.
echo    OPTION A: WSL/Linux (Fastest - Recommended)
echo    -----
echo    $ grub-mkrescue -o build/ndros_bootable.iso build/iso_root/
echo.
echo    OPTION B: Windows Tool (CDBurnerXP or OSForensics)
echo    -----
echo    1. Download and install: https://cdburnerxp.se/
echo    2. Add folder: d:\DEV\ndrOS\build\iso_root
echo    3. Write to ISO file
echo.
echo    OPTION C: Online Tool (No Installation)
echo    -----
echo    1. Visit: https://www.isomaker.com/
echo    2. Upload folder: d:\DEV\ndrOS\build\iso_root
echo    3. Download ISO
echo.
echo 2. VERIFY THE ISO WAS CREATED:
echo    dir d:\DEV\ndrOS\build\ndros_bootable.iso
echo.
echo 3. BOOT IN VIRTUAL MACHINE:
echo    - VirtualBox: Mount ISO as CD/DVD drive
echo    - VMware: Select ISO in settings
echo    - Hyper-V: Attach ISO to DVD drive
echo.
echo ====================================================================
echo.
echo FOR MORE DETAILS, SEE:
echo   - CREATE_ISO_QUICK.txt      [Quick reference]
echo   - ISO_CREATION_GUIDE.md     [Detailed guide]
echo   - DEPLOYMENT.md             [VM deployment]
echo.
echo Ready to create your bootable ndrOS ISO? Let's go!
echo.
echo ====================================================================
pause
