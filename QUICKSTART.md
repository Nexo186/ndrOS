# ndrOS Operating System - Quick Start Guide

## What You Have

A fully-structured **x86-32 bit operating system** with:

✅ **Bootloader** - Two-stage boot process (BIOS compatible)
✅ **Kernel** - Process management, memory management, interrupts
✅ **Device Drivers** - Graphics (VBE), Disk, Keyboard, Timer, Video
✅ **Graphical User Interface** - Window manager with widgets
✅ **Shell** - Command interpreter with built-in utilities
✅ **File System** - Virtual file system with file operations
✅ **System Configuration** - Config files and settings

## File Structure

```
ndrOS/
├── boot/              - Bootloader (stage 1 & 2)
├── kernel/            - Core kernel implementation
├── drivers/           - Device drivers
├── gui/               - GUI framework and window manager
├── bin/               - System shell and utilities
├── fs/                - File system implementation
├── lib/               - Standard libraries
├── etc/               - Configuration files
├── build/             - Build artifacts and outputs
├── build.sh           - Linux/Unix build script
├── build.bat          - Windows preparation script
├── create-wim.sh      - WIM file creation (Linux)
├── create-wim.bat     - WIM preparation (Windows)
├── Makefile           - GNU Make configuration
├── README.md          - Detailed documentation
├── DEPLOYMENT.md      - VM testing guide
└── REFERENCE.md       - API reference
```

## Building the OS

### On Linux/WSL:
```bash
bash build.sh           # Compile everything
bash create-wim.sh      # Create WIM file
```

### On Windows:
```batch
build.bat               # Prepare build
REM Then use WSL or Linux to compile
```

## Creating Bootable Image

### Linux/WSL:
```bash
# The create-wim.sh script automatically creates:
# - ndros.wim (Windows Imaging Format)
# - ndros_bootable.iso (Bootable ISO)
```

### Windows:
```batch
create-wim.bat
REM Then use wimlib tools if installed, or:
REM wimlib-imagex capture build\wim_content ndros.wim "ndrOS" --compress=maximum
```

## Deploying to Virtual Machine

### VirtualBox:
1. **Create VM**: Other/Unknown, 512MB RAM, 4GB disk
2. **Mount ISO**: Select `ndros_bootable.iso`
3. **Boot**: Press Start
4. **Log in**: System boots automatically to shell

### VMware:
1. Create Linux VM, 512MB RAM
2. Mount `ndros_bootable.iso` in CD/DVD
3. Power on VM
4. System boots to shell

### Hyper-V:
1. Create Generation 1 VM, 512MB RAM
2. Attach `ndros_bootable.iso`
3. Start VM
4. Boot from ISO

### KVM/QEMU:
```bash
qemu-system-i386 -m 512 -hda disk.img -cdrom ndros_bootable.iso
```

## Default Boot Experience

After boot, you'll see:
```
================================
  ndrOS Kernel v1.0.0
  Built: [date]
  Memory: 262144 KB
================================

System initialization complete.
Starting graphical environment...

========================================
  ndrOS Shell v1.0
  Type 'help' for available commands
========================================

ndros> _
```

## Available Commands

| Command | Function |
|---------|----------|
| `help` | Show available commands |
| `clear` | Clear screen |
| `echo [text]` | Print text |
| `ls` | List directory |
| `mkdir [dir]` | Create directory |
| `cd [dir]` | Change directory |
| `pwd` | Print working directory |
| `sys` | Show system information |
| `gui` | Start GUI environment |
| `shutdown` | Power off system |

## System Features

### Kernel Features:
- Protected mode (32-bit)
- Memory management (malloc/free)
- Process creation and scheduling
- Interrupt handling (256 interrupts)
- Context switching

### Device Support:
- VBE graphics (1024x768 @ 32-bit)
- IDE/SATA disk controller
- PS/2 keyboard
- PIT timer
- VGA text mode

### GUI Features:
- Window manager
- Widget framework (buttons, labels, textboxes)
- Color support (RGB 32-bit)
- Desktop wallpaper
- Theme system

### File System:
- Directory operations
- File create/read/write
- File permissions
- Inode structure

## Important Files

**Bootloader**: 
- [boot/bootloader.asm](boot/bootloader.asm) - Stage 1
- [boot/stage2.asm](boot/stage2.asm) - Stage 2

**Kernel**:
- [kernel/kernel.c](kernel/kernel.c) - Main kernel
- [kernel/kernel.h](kernel/kernel.h) - Definitions
- [kernel/interrupts.c](kernel/interrupts.c) - IDT handling
- [kernel/pic.c](kernel/pic.c) - Interrupt controller

**Drivers**:
- [drivers/vbe_driver.c](drivers/vbe_driver.c) - Graphics
- [drivers/disk_driver.c](drivers/disk_driver.c) - Storage
- [drivers/keyboard_driver.c](drivers/keyboard_driver.c) - Input
- [drivers/timer_driver.c](drivers/timer_driver.c) - System timer

**GUI**:
- [gui/gui_manager.c](gui/gui_manager.c) - Window manager
- [gui/gui.h](gui/gui.h) - GUI API

**Shell**:
- [bin/shell.c](bin/shell.c) - Command shell
- [bin/shell.h](bin/shell.h) - Shell definitions

**File System**:
- [fs/filesystem.c](fs/filesystem.c) - File operations
- [fs/filesystem.h](fs/filesystem.h) - FS definitions

## Customization

### Adding Commands:
Edit [bin/shell.c](bin/shell.c):
```c
static int cmd_mycommand(const char *args) {
    printf("My command output\n");
    return 1;
}

// Add to command table
{"mycommand", "Description", cmd_mycommand}
```

### Adding Device Drivers:
1. Create [drivers/mydriver.c](drivers/mydriver.c)
2. Initialize in [kernel/kernel.c](kernel/kernel.c) `kmain()`
3. Add interrupt handlers
4. Recompile and test

### Modifying GUI:
Edit [gui/gui_manager.c](gui/gui_manager.c) to:
- Add new widget types
- Modify colors
- Change layout
- Add input handling

## Troubleshooting

**VM won't boot:**
- Check ISO file integrity
- Verify boot device in VM BIOS
- Allocate minimum 256MB RAM
- Check CPU supports virtualization

**Black screen after boot:**
- Wait 15 seconds (system initializing)
- Check kernel is loading (add print statements)
- Verify bootloader compiled correctly

**No cursor/keyboard input:**
- Click inside VM window to focus
- Keyboard driver may need time to initialize
- Check keyboard controller is enabled

**Slow performance:**
- Increase VM RAM to 1GB
- Allocate 2+ CPU cores
- Use SSD for host storage

## WIM File Specifications

**Format**: Windows Imaging Format
**Size**: ~50-100 MB (compressed)
**Compression**: Maximum LZMS
**Bootable**: Yes (via ISO)
**Compatibility**:
- VirtualBox ✓
- VMware ✓
- Hyper-V ✓
- KVM/QEMU ✓
- Physical deployment (with bootloader)

## System Specifications

| Component | Value |
|-----------|-------|
| Architecture | x86 32-bit |
| Kernel | 1.0.0 |
| Memory | 256 MB (configurable) |
| Display | 1024x768 @ 32-bit |
| Max Processes | 256 |
| Max Files | 1024 |
| Max Windows | 256 |

## Next Steps

1. **Boot in VM**: Test the system running in a virtual machine
2. **Explore Shell**: Try various commands
3. **Review Code**: Read source files to understand implementation
4. **Modify**: Add new features or drivers
5. **Extend**: Develop applications for ndrOS

## Additional Documentation

- [README.md](README.md) - Comprehensive project documentation
- [DEPLOYMENT.md](DEPLOYMENT.md) - Detailed VM testing guide
- [REFERENCE.md](REFERENCE.md) - Complete API reference
- Source file comments for implementation details

## Key Takeaways

✅ Complete working OS with bootloader
✅ Real x86 kernel with essential features
✅ Fully functional GUI framework
✅ Interactive shell with commands
✅ Device driver architecture
✅ File system support
✅ Ready for VM deployment as WIM/ISO
✅ Educational and extensible codebase

---

**Welcome to ndrOS! Ready to boot your custom OS.** 🚀
