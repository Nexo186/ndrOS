# Build and boot ndrOS

## Requirements

- Windows with [MSYS2](https://www.msys2.org/) installed.
- The MSYS2 UCRT64 environment.
- Clang, LLD, xorriso, and the standard MSYS2 build tools.

Install the dependencies from the MSYS2 UCRT64 terminal:

```sh
pacman -Syu
pacman -S --needed base-devel mingw-w64-ucrt-x86_64-clang \
  mingw-w64-ucrt-x86_64-lld xorriso
```

If `pacman -Syu` updates the MSYS2 runtime, close and reopen the terminal before
installing the remaining packages.

## Build

Open the repository in the UCRT64 terminal and run:

```sh
./build.sh
```

You can also build from PowerShell at the repository root:

```powershell
.\build.bat
```

The kernel and bootable image are written to `build/kernel.elf` and
`build/ndros.iso`. The ISO uses the included Syslinux BIOS boot files and
xorriso to load the Multiboot kernel. A successful build prints the ISO path.

## Boot in VirtualBox

1. Create a 32-bit x86 guest. Select **Other/Unknown** if no suitable OS type is listed.
2. Leave EFI disabled so the guest uses BIOS firmware.
3. Attach `build/ndros.iso` to the optical drive and put optical media first in the boot order.
4. Start the VM. The kernel should enter its text shell.

The graphical interface and persistent filesystem are incomplete. The `gui`
command currently reports that framebuffer setup is not implemented.

## Boot files and license

The ISO boot path uses `tools/syslinux/bios`. The project’s old hand-written
BIOS bootloader drafts are kept in the local, Git-ignored `project-notes/`
archive and are not part of the supported build. Syslinux is separately
licensed; see `tools/syslinux/COPYING`.
