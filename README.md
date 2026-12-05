# ndrOS

ndrOS is an experimental 32-bit x86 operating-system project built for learning
about kernel development, BIOS boot, interrupts, and low-level device I/O. It
produces a bootable BIOS ISO and starts in a text command-line shell.

[Download the latest ISO](https://github.com/muhammodnader-design/ndrOS/releases/latest) · [Build and boot guide](QUICKSTART.md)

## Project status

The current build boots in VirtualBox using a BIOS El Torito ISO. The kernel
initializes a VGA text console, PS/2 keyboard input, the 8259 PIC, and the PIT
timer, then starts the shell.

This is an early hobby project, not a general-purpose operating system. The
graphical interface is not available yet, and several filesystem and shell
operations are demonstrations rather than persistent implementations. The
`gui` command reports that framebuffer support is incomplete.

## Try it

1. Download `ndros.iso` from [Releases](https://github.com/muhammodnader-design/ndrOS/releases).
2. Create a 32-bit x86 VirtualBox guest using BIOS firmware.
3. Attach the ISO to the optical drive and boot from it.

## Build on Windows

Builds use MSYS2 UCRT64, Clang, LLD, and xorriso. The BIOS boot files needed to
load the Multiboot kernel are included under `tools/syslinux/bios`.

```sh
pacman -S --needed base-devel mingw-w64-ucrt-x86_64-clang \
  mingw-w64-ucrt-x86_64-lld xorriso
./build.sh
```

From PowerShell, run `.\build.bat` from the repository root. The resulting
image is `build/ndros.iso`. See [QUICKSTART.md](QUICKSTART.md) for setup details.

## Shell

`help`, `clear`, `echo`, `pwd`, `sys`, and `ls` are available. `sys` reports
usable RAM supplied by the Multiboot loader and uptime from PIT ticks. `ls`
queries the VFS; at present it reports an empty in-memory root. `mkdir`, `cd`,
`cat`, `gui`, and `shutdown` clearly report that their backing functionality is
not implemented yet.

`crash <div0|breakpoint|opcode|gp>` deliberately raises a CPU exception to
exercise the kernel's diagnostic path. The kernel prints the exception name,
vector, error code, instruction pointer, and register state, then halts. Use it
only in a VM.

Kernel messages are mirrored to COM1 (115200 baud, 8N1) for log capture; see
[QUICKSTART.md](QUICKSTART.md).

## Repository layout

- `boot/`, `kernel/`: Multiboot entry point, linker script, kernel, and interrupt stubs.
- `drivers/`: VGA text, keyboard, timer, disk, and VBE driver code.
- `bin/`: command-line shell.
- `fs/`, `gui/`: early filesystem and graphical-interface work.
- `tools/syslinux/`: BIOS boot files and their separate license.

## Licensing

The project is licensed under the MIT License. Bundled Syslinux components have
their own license; see [tools/syslinux/COPYING](tools/syslinux/COPYING) and
[tools/syslinux/README](tools/syslinux/README).
