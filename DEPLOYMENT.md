ndrOS Virtual Machine Deployment Guide
======================================

Overview
--------
This guide explains how to deploy and test ndrOS in a virtual machine environment.

System Requirements
-------------------
- Host OS: Windows, Linux, or macOS
- Virtualization software: VirtualBox, VMware, Hyper-V, or KVM
- Disk space: 2 GB minimum
- RAM: 512 MB minimum for VM
- WIM file: ndros.wim (Windows Imaging Format)

WIM File Creation
-----------------

1. WINDOWS DEPLOYMENT:
   
   Prerequisites:
   - wimlib tools installed
   - Or wimboot utility for WIM boot
   
   Using wimlib-imagex:
   $ wimlib-imagex capture build/wim_content ndros.wim "ndrOS" --compress=maximum
   
   Deploying to VHD (Hyper-V):
   $ wimlib-imagex extract ndros.wim 1 ndros.vhd

2. LINUX/WSL DEPLOYMENT:
   
   Prerequisites:
   - wimlib installed
   - GRUB tools
   - xorriso (for ISO creation)
   
   Creating bootable ISO:
   $ bash create-wim.sh
   
   This creates:
   - ndros.wim (WIM image)
   - ndros_bootable.iso (Bootable ISO)

3. MACOS DEPLOYMENT:
   
   Use VirtualBox:
   - Mount ISO directly
   - Or convert WIM to VMDK using Linux tools
   
VirtualBox Setup
----------------

1. Create New Virtual Machine:
   - Name: ndrOS
   - Type: Other
   - Version: Other/Unknown
   - Memory: 512 MB (minimum)
   - Hard drive: Create new 4 GB disk
   - Format: VDI

2. Configure VM:
   - CPU: 1 core (or more)
   - Display: 64 MB VRAM
   - Network: NAT
   - Boot device: ISO or floppy

3. Install ndrOS:
   - Mount ndros_bootable.iso
   - Start VM
   - System boots automatically

4. Expected Boot Sequence:
   - Bootloader initializes
   - "ndrOS Bootloader v1.0" message
   - Kernel loads
   - System initializes
   - GUI environment starts (or shell prompt)

VMware Setup
-----------

1. Create VM:
   - Linux (Other) architecture
   - 512 MB RAM
   - 4 GB disk
   - Single CPU

2. Attach ISO:
   - Right-click VM > Settings
   - CD/DVD > Use ISO file
   - Select ndros_bootable.iso

3. Boot VM:
   - Power on
   - Select boot from ISO

Hyper-V Setup
-----------

1. Create VM:
   - Generation 1
   - Memory: 512 MB
   - New virtual disk: 5 GB
   - Install from ISO

2. Attach ISO:
   - VM Settings > DVD Drive
   - Select ndros_bootable.iso
   - Click Apply

3. Start VM:
   - VM will boot from ISO

KVM/QEMU Setup
--------------

1. Create VM:
   $ qemu-img create -f qcow2 ndros.qcow2 5G

2. Boot with ISO:
   $ qemu-system-i386 -m 512 -hda ndros.qcow2 -cdrom ndros_bootable.iso

3. To boot WIM directly:
   Extract WIM to disk:
   $ wimlib-imagex extract ndros.wim 1 ndros.img
   
   Boot image:
   $ qemu-system-i386 -m 512 -hda ndros.img

Post-Boot Operations
--------------------

1. Default Shell Prompt:
   ndros> _
   
2. Available Commands:
   - help: Show command list
   - ls: List files
   - mkdir: Create directory
   - cd: Change directory
   - sys: Show system info
   - gui: Start graphical environment
   - shutdown: Power off system

3. GUI Environment:
   - Click to focus windows
   - Use mouse for interaction
   - Right-click for context menu
   - Close button to exit application

Troubleshooting
---------------

Issue: VM doesn't boot
Solution:
- Verify ISO/WIM file integrity
- Check VM boot order (CD should be first)
- Ensure 5+ MB free VRAM in VM settings
- Check BIOS/UEFI settings (enable VT-x/AMD-V)

Issue: Black screen after boot
Solution:
- Wait 10-15 seconds (system initializing)
- Check VM CPU/RAM allocation
- Verify graphics driver loaded (VBE)

Issue: Keyboard not responding
Solution:
- Click inside VM window to focus
- Keyboard driver may need initialization
- Check Event Log for keyboard errors

Issue: Slow performance
Solution:
- Increase VM RAM to 1 GB
- Allocate 2 CPU cores
- Disable unnecessary services
- Check host system resources

Advanced Configuration
---------------------

1. Network Connectivity:
   - Edit etc/config.ini
   - Set network enabled = true
   - Configure IP settings
   - Recompile kernel with network driver

2. Persistent Storage:
   - Format disk from shell
   - Mount /dev/sda
   - Create file system
   - Configure mount points

3. Custom Applications:
   - Compile with kernel API
   - Link against libc
   - Package in bin/ directory
   - Test in VM environment

System Information
------------------

OS: ndrOS v1.0.0
Kernel: 1.0.0
Architecture: x86 32-bit
Max Memory: 512 MB (configurable)
Process Limit: 256
File Limit: 1024

Default Configuration:
- Display: 1024x768 graphics
- Color Depth: 32-bit
- Shell Theme: Default dark
- Network: Disabled
- Security: Standard

Building from Source
--------------------

For development/modification:

1. Linux/WSL:
   $ bash build.sh         # Full compile
   $ bash create-wim.sh    # Create WIM

2. Windows:
   > build.bat             # Preparation
   Then use WSL/Linux for actual build

3. Direct Tools:
   $ nasm -f bin boot/bootloader.asm -o bootloader.bin
   $ gcc -m32 -c kernel/kernel.c -o kernel.o
   $ ld -m elf_i386 -o kernel.elf kernel.o

Support & Documentation
------------------------

File Structure:
- /boot/ - Bootloader and firmware
- /kernel/ - Core kernel
- /drivers/ - Device drivers
- /gui/ - GUI framework
- /bin/ - System utilities and shell
- /fs/ - File system
- /etc/ - Configuration

For Issues:
1. Check build logs during compilation
2. Review source code comments
3. Analyze VM console output
4. Test individual drivers
5. Enable debug mode (if available)

Performance Tips
----------------

1. VM Tuning:
   - Allocate minimum 2 CPU cores
   - 768 MB RAM for good performance
   - Use SSD storage for host
   - Enable 3D acceleration if available

2. System Tuning:
   - Edit etc/config.ini
   - Optimize driver parameters
   - Reduce background tasks
   - Monitor resource usage

Testing Checklist
-----------------

Before deployment, verify:

☐ Bootloader initializes correctly
☐ Kernel loads without errors
☐ Memory management functional
☐ Interrupt handling working
☐ Device drivers initialize
☐ GUI renders properly
☐ Shell accepts commands
☐ File operations work
☐ Process creation succeeds
☐ System shutdown cleanly

Conclusion
-----------

You now have a complete ndrOS deployment package. The WIM file is bootable 
in any compatible virtual machine and includes all necessary system files 
and drivers for a fully functional operating system environment.

For additional information, consult the README.md and individual source files.

Good luck with your ndrOS exploration!
