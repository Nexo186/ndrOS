ndrOS Operating System Project
================================

Project Structure:
==================

/boot/
  - bootloader.asm   : First stage bootloader (512 bytes)
  - stage2.asm       : Second stage bootloader (Extended functionality)

/kernel/
  - kernel.c         : Main kernel implementation
  - kernel.h         : Kernel headers and definitions

/drivers/
  - vbe_driver.c/h   : VESA BIOS Extensions (graphics)
  - disk_driver.c/h  : IDE/SATA disk controller
  - video_driver.c   : VGA text mode

/gui/
  - gui_manager.c    : Window manager and GUI framework
  - gui.h            : GUI definitions

/bin/
  - shell.c/h        : Command-line shell and interpreter

/fs/
  - filesystem.c/h   : File system implementation

/etc/
  - config.ini       : System configuration

/lib/
  - (Standard library implementations)

Build System:
=============

Windows Build:
  build.bat          : Windows batch build script
  
Linux/Unix Build:
  Makefile          : GNU Make configuration
  build.sh          : Shell build script
  create-wim.sh     : WIM image creation

Features:
=========

✓ x86-32 bit bootloader
✓ Protected mode kernel
✓ Memory management (malloc/free)
✓ Process/task management
✓ Interrupt handling
✓ Device drivers (graphics, disk)
✓ GUI with window manager
✓ Shell with commands
✓ File system support
✓ Configuration system

Compilation Requirements:
=========================

Linux/Unix:
  - GCC (gcc)
  - NASM assembler
  - GNU Make
  - wimlib tools (for WIM creation)
  - GRUB tools (for ISO creation)

Windows:
  - MinGW GCC or MSVC
  - NASM assembler
  - wimlib (optional)

Building:
=========

Linux/Unix:
  $ bash build.sh              # Full compile
  $ bash create-wim.sh         # Create WIM file
  
Windows (WSL recommended):
  C:\> build.bat              # Prepare build
  $ bash build.sh             # Compile

Creating Bootable Image:
========================

From WIM file:
  wimlib-imagex extract ndros.wim 1 output_dir/
  
Create ISO:
  grub-mkrescue -o ndros.iso iso_root/

Deploy to VM:
  1. Copy WIM to VM storage
  2. Boot from ISO
  3. Start system

System Specifications:
=====================

Architecture:    x86 32-bit
Memory:          256 MB
Video:           1024x768 with VBE
File System:     Custom VFS
Max Processes:   256
Max Files:       1024

Default Commands:
=================

help       - Show available commands
clear      - Clear screen
echo       - Print text
ls         - List directory
mkdir      - Create directory
cd         - Change directory
pwd        - Print working directory
cat        - Show file contents
sys        - Show system info
gui        - Start GUI environment
shutdown   - Shutdown system

Future Enhancements:
====================

- FAT32/NTFS file system support
- Network stack (TCP/IP)
- USB driver
- AHCI/NVMe support
- UEFI support
- Multi-core support
- POSIX API
- Package manager
- Development tools (compiler, debugger)
- 3D graphics acceleration

License:
========

Educational use - See LICENSE file

Contact & Support:
==================

Project: ndrOS
Version: 1.0.0
Updated: 2026

This is an educational operating system project designed for:
- Learning OS internals
- Understanding bootloaders
- Kernel development
- Driver programming
- Virtual machine testing

For detailed documentation, see individual source files.
