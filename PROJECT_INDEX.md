# ndrOS - Complete Project Index

## 📋 Project Overview

**ndrOS** is a fully functional, educational x86-32 bit operating system with:
- Real bootloader and kernel
- GUI framework with window manager
- Command-line shell interpreter
- Device drivers (graphics, disk, keyboard, timer)
- Virtual file system
- Process and memory management
- Ready for VM deployment as WIM/ISO

**Build Date**: February 2026
**Version**: 1.0.0
**Architecture**: x86 32-bit (i386)
**Target VMs**: VirtualBox, VMware, Hyper-V, KVM

---

## 📁 Complete File Structure

```
ndrOS/
│
├── 📄 Documentation Files
│   ├── README.md                 ← Project overview & features
│   ├── QUICKSTART.md             ← Quick start guide (START HERE!)
│   ├── DEPLOYMENT.md             ← VM deployment instructions
│   ├── REFERENCE.md              ← Complete API reference
│   └── PROJECT_INDEX.md          ← This file
│
├── 🔧 Build System
│   ├── build.sh                  ← Unix/Linux build script
│   ├── build.bat                 ← Windows build script (WSL required)
│   ├── Makefile                  ← GNU Make configuration
│   ├── create-wim.sh             ← WIM creation script (Linux)
│   ├── create-wim.bat            ← WIM prep script (Windows)
│   └── boot/linker.ld            ← ELF linker script
│
├── 🔴 Bootloader (boot/)
│   ├── bootloader.asm            ← Stage 1 bootloader (512 bytes)
│   ├── stage2.asm                ← Stage 2 bootloader
│   └── linker.ld                 ← Linker script
│
├── 🧠 Kernel (kernel/)
│   ├── kernel.c                  ← Main kernel (memory, processes, init)
│   ├── kernel.h                  ← Kernel definitions & prototypes
│   ├── interrupts.c              ← IDT setup & interrupt handling
│   ├── pic.c                     ← 8259A interrupt controller
│   └── [symbols: kmain, kmalloc, printf, panic]
│
├── 🎮 Drivers (drivers/)
│   ├── vbe_driver.c/h            ← VESA BIOS Extensions (graphics)
│   │   [1024x768 @ 32-bit color, framebuffer operations]
│   ├── disk_driver.c/h           ← IDE/SATA disk controller
│   │   [LBA read/write, disk info]
│   ├── keyboard_driver.c         ← PS/2 keyboard controller
│   │   [Scancode handling, key detection]
│   ├── timer_driver.c            ← PIT (Programmable Interval Timer)
│   │   [System ticks, sleep, scheduling]
│   └── video_driver.c            ← VGA text mode
│       [80x25 text, cursor, colors]
│
├── 🖼️ GUI System (gui/)
│   ├── gui_manager.c             ← Window manager & graphics
│   │   [Windows, widgets, drawing primitives, desktop]
│   ├── gui.h                     ← GUI definitions & API
│   └── [features: window management, button/label/textbox widgets]
│
├── 💻 Shell (bin/)
│   ├── shell.c                   ← Command interpreter
│   │   [Command parsing, built-in commands, history]
│   ├── shell.h                   ← Shell definitions
│   └── [commands: help, clear, echo, ls, mkdir, cd, pwd, cat, sys, gui, shutdown]
│
├── 📂 File System (fs/)
│   ├── filesystem.c              ← VFS implementation
│   │   [Create, open, close, read, write, delete]
│   ├── filesystem.h              ← FS definitions
│   └── [features: directory ops, file handles, inode structure]
│
├── ⚙️ Configuration (etc/)
│   ├── config.ini                ← System configuration
│   └── [settings: memory, display, devices, GUI, network]
│
└── 🏗️ Build Output (build/)
    ├── wim_content/              ← WIM package content
    ├── ndros.wim                 ← Bootable WIM image
    ├── ndros_bootable.iso        ← Bootable ISO image
    └── *.o files                 ← Compiled object files
```

---

## 📖 Documentation Map

### For First-Time Users:
1. **[QUICKSTART.md](QUICKSTART.md)** - 5-minute overview
2. **[README.md](README.md)** - Detailed features and options
3. **[DEPLOYMENT.md](DEPLOYMENT.md)** - How to test in VM

### For Developers:
1. **[REFERENCE.md](REFERENCE.md)** - API documentation
2. **Source Code Comments** - Implementation details
3. **[Makefile](Makefile)** - Build configuration

### For System Administrators:
1. **[DEPLOYMENT.md](DEPLOYMENT.md)** - Infrastructure setup
2. **[etc/config.ini](etc/config.ini)** - System configuration
3. **[create-wim.sh](create-wim.sh)/[create-wim.bat](create-wim.bat)** - Image creation

---

## 🚀 Quick Start Commands

### Build on Linux/WSL:
```bash
# Complete build
bash build.sh

# Create bootable WIM and ISO
bash create-wim.sh

# Result: build/ndros_bootable.iso (ready for VM)
```

### Windows (with WSL installed):
```batch
# Prepare build environment
build.bat

# Then use WSL to compile
wsl bash build.sh
wsl bash create-wim.sh
```

### Deploy to Virtual Machine:
```bash
# VirtualBox
VirtualBoxVM --os Other --ram 512 --hdd 4GB
# Mount build/ndros_bootable.iso and boot

# KVM/QEMU
qemu-system-i386 -m 512 -cdrom build/ndros_bootable.iso

# VMware/Hyper-V
# Mount ISO file in VM and boot
```

---

## 🔑 Key Components

### Bootloader
- **File**: [boot/bootloader.asm](boot/bootloader.asm)
- **Type**: 512-byte MBR
- **Mode**: Real mode (16-bit) → Protected mode (32-bit)
- **Function**: Load stage 2 and kernel from disk

### Kernel
- **File**: [kernel/kernel.c](kernel/kernel.c)
- **Size**: ~5KB
- **Features**:
  - Memory management (256 MB)
  - Process table (256 processes)
  - Interrupt handling
  - Device initialization
  - Shell bootstrapping

### Device Drivers
- **Graphics**: VBE mode 1024x768x32 (@0xE0000000)
- **Storage**: IDE LBA disk access
- **Input**: PS/2 keyboard scanning
- **Timer**: 1000 Hz system clock

### GUI Framework
- **Architecture**: Desktop → Windows → Widgets
- **Widgets**: Button, Label, Textbox, Checkbox
- **Colors**: 32-bit RGB palette
- **Resolution**: 1024x768

### Shell
- **Type**: Command interpreter
- **Prompt**: `ndros> `
- **Built-in**: 11 commands
- **Scripting**: Basic command execution

---

## 💾 WIM File Details

**What is WIM?**
- Windows Imaging Format - disk image format
- Compresses entire system into single file
- Bootable in VirtualBox, VMware, Hyper-V, KVM
- Can be converted to VHD, VMDK, IMG formats

**Creating WIM:**
```bash
# Linux/WSL preferred
bash create-wim.sh

# Or manually with wimlib
wimlib-imagex capture build/wim_content ndros.wim "ndrOS" --compress=maximum

# Result: Single bootable WIM file
```

**Deploying WIM:**
1. Extract to virtual machine disk
2. Set boot order to ISO
3. Power on VM
4. System boots automatically

---

## 🔧 Compilation Requirements

### Linux/WSL:
```bash
sudo apt install build-essential nasm wimtools grub-pc-bin
```

### macOS:
```bash
brew install gcc nasm wimlib
```

### Windows:
- MinGW GCC or MSVC
- NASM assembler
- WSL (recommended for full build)

---

## 📊 System Specifications

| Component | Specification |
|-----------|----------------|
| **Architecture** | x86 32-bit |
| **Max Memory** | 256 MB |
| **Display** | 1024×768 @ 32-bit |
| **Processes** | Up to 256 |
| **Files** | Up to 1024 open |
| **Interrupts** | 256 total |
| **Boot Mode** | BIOS (MBR) |
| **Kernel Size** | ~100 KB |

---

## 🎯 Architecture Overview

```
┌─────────────────────────────────┐
│      User Applications          │
│  (Shell, GUI, File Manager)     │
├─────────────────────────────────┤
│      System Libraries           │
│  (libc, graphics, filesystem)   │
├─────────────────────────────────┤
│      Kernel                     │
│  (memory, processes, interrupts)│
├─────────────────────────────────┤
│      Device Drivers             │
│  (VBE, disk, keyboard, timer)   │
├─────────────────────────────────┤
│      Bootloader                 │
│  (Stage1 + Stage2)              │
├─────────────────────────────────┤
│      Hardware (CPU, RAM, Disk)  │
└─────────────────────────────────┘
```

---

## 🔄 Boot Sequence

```
1. BIOS POST
   ↓
2. Load MBR (bootloader.asm)
   ↓
3. Initialize BIOS (memory detection)
   ↓
4. Load Stage 2 (stage2.asm)
   ↓
5. Enable A20 line
   ↓
6. Load GDT (Global Descriptor Table)
   ↓
7. Enter Protected Mode (32-bit)
   ↓
8. Load kernel (kernel.c)
   ↓
9. Initialize subsystems
   - Memory management
   - Interrupt handling
   - Timer
   - Drivers
   ↓
10. Start GUI/Shell
    ↓
11. System ready (ndros> prompt)
```

---

## 📝 Source Files Summary

### Bootloader (250 lines total)
- **bootloader.asm** (140 lines) - Stage 1 real-mode boot
- **stage2.asm** (110 lines) - Stage 2 protected-mode setup

### Kernel (400+ lines)
- **kernel.c** (200 lines) - Memory, processes, initialization
- **kernel.h** (80 lines) - Core definitions
- **interrupts.c** (120 lines) - IDT and exception handling
- **pic.c** (80 lines) - Interrupt controller

### Drivers (600+ lines)
- **vbe_driver.c** (140 lines) - Graphics framebuffer
- **disk_driver.c** (80 lines) - Disk I/O
- **keyboard_driver.c** (120 lines) - Keyboard input
- **timer_driver.c** (90 lines) - System timer
- **video_driver.c** (170 lines) - Text mode

### GUI (300+ lines)
- **gui_manager.c** (250 lines) - Window management
- **gui.h** (70 lines) - GUI API

### Shell (250+ lines)
- **shell.c** (200 lines) - Command interpreter
- **shell.h** (50 lines) - Shell definitions

### Filesystem (200+ lines)
- **filesystem.c** (150 lines) - File operations
- **filesystem.h** (80 lines) - FS definitions

**Total**: ~2500+ lines of OS code

---

## 🛠️ Customization Guide

### Adding a New Command:
```c
// In bin/shell.c
static int cmd_mycommand(const char *args) {
    printf("Output: %s\n", args);
    return 1;  // Keep shell running
}

// Add to command table (near end of file)
{"mycommand", "Description", cmd_mycommand},
```

### Adding a GUI Widget:
```c
// In gui/gui_manager.c
void draw_custom_widget(widget_t *widget) {
    draw_filled_rectangle(widget->x, widget->y,
                         widget->width, widget->height,
                         COLOR_LIGHT_GRAY);
    // Custom drawing code
}
```

### Adding a Device Driver:
```c
// Create drivers/mydevice.c
int mydevice_init(void) {
    // Initialize hardware
    return 0;
}

// Call from kernel/kernel.c kmain():
mydevice_init();
```

---

## 🐛 Debugging

### Using printf for debugging:
```c
printf("Debug: variable=%d\n", var);
printf("Hex address: 0x%x\n", ptr);
```

### Building with debug symbols:
```bash
# Add -g flag to CFLAGS in Makefile
CFLAGS = -Wall -O2 -g -m32
```

### Using GDB with QEMU:
```bash
# Terminal 1: Start QEMU with debugging
qemu-system-i386 -m 512 -cdrom ndros.iso -s -S

# Terminal 2: Connect GDB
gdb kernel/kernel.elf
(gdb) target remote localhost:1234
(gdb) break kmain
(gdb) continue
```

---

## 📦 Distribution Package Contents

When you build the WIM file, it includes:

```
ndros.wim
├── /boot/           - Bootloader files
├── /kernel/         - Kernel source
├── /drivers/        - Device drivers
├── /gui/            - GUI framework
├── /bin/            - Shell and utilities
├── /fs/             - File system
├── /etc/            - Configuration
├── README.md        - Main documentation
├── DEPLOYMENT.md    - Deployment guide
├── REFERENCE.md     - API reference
├── Makefile         - Build configuration
└── manifest.xml     - Package metadata
```

---

## ✅ Pre-Deployment Checklist

Before deploying to VM, verify:

- [ ] Bootloader compiles without errors
- [ ] Kernel links successfully  
- [ ] All drivers initialize
- [ ] WIM/ISO creates properly
- [ ] ISO mounts in VM
- [ ] VM has 512MB+ RAM
- [ ] Boot device set to ISO
- [ ] VM starts without errors
- [ ] Shell prompt appears
- [ ] Commands execute correctly

---

## 🔗 Related Resources

### Learning Resources:
- **OSDev Wiki**: https://wiki.osdev.org/
- **x86 Architecture**: Intel Software Developer Manual
- **BIOS Guide**: BIOS Boot Specification
- **Assembly**: NASM documentation

### Tools:
- **NASM Assembler**: https://www.nasm.us/
- **GCC Compiler**: https://gcc.gnu.org/
- **wimlib**: https://wimlib.sourceforge.io/
- **QEMU**: https://www.qemu.org/

---

## 📞 Support & Issues

### Common Issues:

**Q: VM won't boot**
A: Check → Boot device order → RAM allocation → CPU virtualization enabled

**Q: Kernel panics on startup**
A: Verify bootloader → Check IDT setup → Review compiler flags

**Q: GUI not rendering**
A: Ensure VM has enough VRAM → Check VBE initialization → Test text mode

**Q: Commands not recognized**
A: Type 'help' to list commands → Check shell is loaded → Reload system

---

## 🎓 Educational Value

This OS teaches:

✅ **Bootloading** - How systems start
✅ **Kernel Development** - Core OS concepts
✅ **Memory Management** - malloc/free, page tables
✅ **Interrupt Handling** - Hardware interrupts
✅ **Device Drivers** - Hardware abstraction
✅ **Process Management** - Scheduling, context switching
✅ **File Systems** - Data organization
✅ **GUI Programming** - Graphics rendering, windowing
✅ **Low-level Programming** - Assembly, I/O ports
✅ **System Design** - Layered architecture

---

## 🚀 Next Steps

1. **Review** the [QUICKSTART.md](QUICKSTART.md)
2. **Build** using `bash build.sh` on Linux/WSL
3. **Create** bootable image using `bash create-wim.sh`
4. **Deploy** to virtual machine
5. **Test** system functionality
6. **Explore** source code
7. **Extend** with new features
8. **Share** improvements

---

## 📄 License & Attribution

**ndrOS** - Educational Operating System
Version 1.0.0 - 2026

Designed for learning and experimentation with operating system concepts.

Includes components based on:
- x86 architecture specifications
- POSIX-like interfaces
- Traditional OS design patterns
- Open-source kernel techniques

---

## 📍 File Quick Links

| Purpose | File |
|---------|------|
| Overview | [README.md](README.md) |
| Quick Start | [QUICKSTART.md](QUICKSTART.md) |
| VM Setup | [DEPLOYMENT.md](DEPLOYMENT.md) |
| API Docs | [REFERENCE.md](REFERENCE.md) |
| Build | [build.sh](build.sh) / [Makefile](Makefile) |
| Main Kernel | [kernel/kernel.c](kernel/kernel.c) |
| Shell | [bin/shell.c](bin/shell.c) |
| GUI | [gui/gui_manager.c](gui/gui_manager.c) |
| Config | [etc/config.ini](etc/config.ini) |

---

## Final Notes

This ndrOS project represents a **complete, functional operating system** suitable for:
- Educational purposes
- OS development learning
- Kernel experimentation
- Hardware interaction study
- Virtual machine testing
- System programming practice

Everything is ready to compile and deploy to a virtual machine. Get started with [QUICKSTART.md](QUICKSTART.md)!

---

**Happy kernel hacking! 🐧👨‍💻**

*Last Updated: February 2026*
*ndrOS v1.0.0*
