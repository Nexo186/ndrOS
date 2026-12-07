# ndrOS architecture overview

**Status:** living document, started 2026-12-07. It describes what exists today
and the direction set by `ndrOS-development-roadmap.md`. When code and this
document disagree, the code wins and this document should be fixed.

## What ndrOS is

ndrOS is a hobby operating system for x86 written in freestanding C and a
small amount of assembly. It is not a Linux clone and does not promise POSIX
compatibility. The goal is a capable command-line OS first and a modest
graphical desktop later.

Two kernels currently coexist:

| Tree | Target | Boot | Status |
|---|---|---|---|
| `boot/`, `kernel/`, `drivers/`, `bin/`, `fs/`, `gui/` | i686 (32-bit) | Multiboot 1 via Syslinux | Legacy baseline, tagged `l0-baseline`, still the released image |
| `arch/x86_64/`, `boot/limine/` | x86-64 | Limine protocol | A1 in progress: boots, serial + framebuffer console, IDT/exceptions, interactive shell |

The legacy kernel is preserved as a reference and teaching target. New
architecture work happens in the 64-bit tree.

## Design rules

These come from the roadmap and apply to every subsystem:

1. The bootloader stays behind an adapter (`arch/x86_64/boot_info.c`). Limine
   structures never reach the memory manager, VFS, scheduler, or shell.
2. Serial output and a visible panic path exist before interrupts.
3. Portable code (`lib/`, shell parser, VFS interfaces) is separated from
   `arch/x86_64/` and `drivers/`. Fixed-width types only; no hosted libc.
4. Monolithic kernel first. User mode and isolation come only after memory
   management, exceptions, and syscalls are dependable.
5. Every subsystem ships with test hooks: allocator invariants, page mapping
   checks, exception paths, filesystem transcripts.
6. One narrow vertical slice at a time; every milestone stays bootable in
   VirtualBox.
7. ndrOS defines its own syscall ABI and shell behavior.
8. Devices are the ones VirtualBox exposes; QEMU is not used.

## Subsystem map

```
boot/limine/          64-bit entry stub, linker script, Limine config/header
arch/x86_64/          64-bit kernel: console, serial, fb, IDT, PIC/PIT, keyboard,
                      shell, boot-info adapter, in-memory VFS
kernel/               32-bit kernel core and interrupts (legacy)
drivers/              32-bit device drivers (legacy), plus serial
bin/, fs/, gui/       32-bit shell, VFS stub, GUI stub (legacy)
tools/                pinned bootloaders (Syslinux, Limine) and font generator
docs/                 this documentation
project-notes/        local handoff notes and sprint records (git-ignored)
```

Architecture documents:

- [memory-management.md](memory-management.md)
- [interrupt-model.md](interrupt-model.md)
- [process-model.md](process-model.md)
- [filesystem-model.md](filesystem-model.md)

Research notes: [../research/linux-inspirations.md](../research/linux-inspirations.md).

## Roadmap alignment

| Milestone | Roadmap intent | Current reality |
|---|---|---|
| L0 | Trusted legacy baseline | Complete: tag `l0-baseline`, acceptance note, repeatable build |
| A1 | 64-bit boot, serial, framebuffer, boot-info adapter, panic, diagnostic prompt | Mostly done: boots via Limine, serial + framebuffer text, IDT with fatal exception dumps, shell parity with the legacy command set, boot-info adapter. Interrupt-driven input is deferred (see below) |
| A2 | Physical allocator, paging API, heap, robust exceptions, interrupt-safe keyboard | Next. Needs ownership of page tables first |
| A3 | Useful CLI + RAM filesystem | Partially scaffolded (shell and VFS interface exist; storage does not) |
| A4 | Persistent block storage | Not started |
| A5 | User mode, ELF loading, scheduling | Not started |
| A6 | Desktop-capable graphics | Not started (framebuffer text console only) |

### Known deviation from the A1 plan

VirtualBox's default APIC + I/O APIC configuration never delivers the 8259
PIC's pending IRQs, and the APIC/IOAPIC MMIO pages are not mapped in the
Limine HHDM. The 64-bit kernel therefore polls the PS/2 controller for
keyboard input. The IDT, PIC, PIT, IRQ stubs, and keyboard ring buffer are
already installed for the switch back to interrupt-driven input once A2 owns
page tables. See [interrupt-model.md](interrupt-model.md).

## Where ideas come from

Linux is used as a library of engineering lessons, not as a specification.
The "adopt / study / later" split is recorded in
[../research/linux-inspirations.md](../research/linux-inspirations.md).
Borrowing the idea does not mean inheriting the implementation or its
complexity.
