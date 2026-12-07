# ndrOS architecture note

**Status:** adopted 2026-12-05. Short decision record for the L0 -> A1 transition.

## Decision

Keep the current 32-bit BIOS/Multiboot kernel as the **legacy i686 baseline** and
develop the next kernel as a separate **x86-64** tree beside it. Do not port the
legacy kernel by copy; reuse only portable ideas (shell command table, text
formatting, keymaps, VFS interfaces) after review.

## Layout

```
boot/, kernel/, drivers/, bin/, fs/, gui/   legacy i686 build (unchanged)
arch/x86_64/                                future 64-bit startup, interrupts, paging
boot/limine/                                future Limine entry + linker script
docs/                                       architecture and design notes
```

The legacy build keeps producing `build/ndros.iso`. The 64-bit build will
produce its own image once A1 starts, so both remain bootable during the
transition.

## Boot protocol

- Legacy: Multiboot 1 via Syslinux `mboot.c32`, BIOS El Torito ISO.
- x86-64: Limine protocol, pinned to a known release with verified hashes.
  Bootloader types stay behind an architecture-owned `boot_info` adapter; the
  memory manager and portable code never see Limine structures.

## Ground rules carried into the new tree

1. Serial output (COM1) before interrupts; fail visibly with a panic path.
2. Copy and validate the memory map and framebuffer description early.
3. Fixed-width types, freestanding C11, no hosted libc in the kernel.
4. Monolithic kernel first; user mode only after memory management,
   exceptions, and syscalls are dependable.
5. Every milestone stays bootable in VirtualBox and gets a short test checklist.
6. QEMU is not used; VirtualBox is the only VM.

## What L0 froze

The legacy baseline is tagged `l0-baseline`. It has working VGA text output,
PS/2 keyboard, PIT, PIC, shell parsing with bounds checks, fatal exception
diagnostics, COM1 serial logging, and a `crash` command for controlled
exception tests. It is a reference and teaching target, not the future
mainline.

## Known platform notes (A1)

- With VirtualBox's default APIC and I/O APIC enabled, the 8259 PIC's pending
  IRQs are not delivered to the CPU. The APIC and I/O APIC MMIO pages
  (`0xFEE00000`, `0xFEC00000`) are reported as plain reserved memory and are
  not mapped in the Limine HHDM, so the kernel cannot configure LINT0 or the
  I/O APIC without owning page tables.
- Until paging and APIC setup land in A2, the 64-bit kernel polls the PS/2
  controller for keyboard input. The IDT, PIC, PIT, ring buffer, and IRQ
  handlers are already in place for the switch back to interrupt-driven input.
