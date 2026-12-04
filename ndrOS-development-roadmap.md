# ndrOS Engineering Roadmap

**Status:** Adopted on 2026-12-04. This is the project roadmap for staged ndrOS development.

**Goal:** evolve ndrOS into a capable command-line operating system and, later, a graphical desktop. The plan keeps the existing bootable system as a learning and regression baseline while moving the mainline kernel toward 64-bit x86.

## Executive recommendation

Do not discard the working 32-bit BIOS build. Preserve it as `legacy-i686` (or a tagged baseline) and use it for a short stabilization sprint: establish repeatable builds and boot checks, correct obvious kernel safety issues, and document which features truly work. Then build the next architecture in parallel as `x86_64`, initially using the Limine boot protocol. Limine supplies a memory map and framebuffer request/response path and can support BIOS and UEFI without writing a bootloader. The protocol and bootloader remain replaceable interfaces; keep their types out of core kernel APIs.

This is a deliberate staged redesign, not a port-by-copy. Preserve reusable ideas and small portable modules (shell command table, text formatting, keymaps, simple VFS interfaces) after reviewing them. Reimplement architecture-specific startup, interrupts, memory, and device drivers against the 64-bit design. Keep the legacy image buildable until the new kernel has its own shell and storage milestones.

## What the repository contains today

The public `main` snapshot inspected on 2026-12-04 contains `boot/`, `kernel/`, `drivers/`, `bin/`, `fs/`, `gui/`, `tools/syslinux/`, `build.sh`, `build.bat`, `QUICKSTART.md`, and `README.md`. It builds C with Clang as `i686-elf`, links `elf32-i386` with LLD, and packages a BIOS El Torito ISO using Syslinux `mboot.c32` and xorriso. The supported run path is a 32-bit VirtualBox guest with EFI disabled.

The documented working path initializes VGA text output, IDT/PIC, PIT, PS/2 keyboard and a shell. `bin/shell.c` has a command table and `help`, `clear`, `echo`, `pwd`, `sys`, and `ls`; `ls` reports an empty volatile root. `fs/filesystem.c` explicitly has no disk backend and its create/open/read/write/mkdir/remove functions return failure. The disk and VBE driver files exist, but their presence should not be treated as a working disk or framebuffer path. `kernel/kernel.c` reports bootloader memory information but its `kmalloc` is a bump-like address calculation and `kfree` simply adds 4096 to a counter; the `process_t` array is not a scheduler. `kernel/interrupts.c` has a basic IDT setup with placeholder handlers, so exception frames, error codes, and IRQ acknowledgement need a focused correctness pass before adding complexity.

These observations matter for scope: the next deliverable should make a small subset solid and observable, rather than adding nominal interfaces for memory, processes, storage, and graphics all at once. Repository-specific references: [README](https://github.com/muhammodnader-design/ndrOS/blob/main/README.md), [QUICKSTART](https://github.com/muhammodnader-design/ndrOS/blob/main/QUICKSTART.md), [build.sh](https://github.com/muhammodnader-design/ndrOS/blob/main/build.sh), [kernel.c](https://github.com/muhammodnader-design/ndrOS/blob/main/kernel/kernel.c), [interrupts.c](https://github.com/muhammodnader-design/ndrOS/blob/main/kernel/interrupts.c), [shell.c](https://github.com/muhammodnader-design/ndrOS/blob/main/bin/shell.c), [filesystem.c](https://github.com/muhammodnader-design/ndrOS/blob/main/fs/filesystem.c), [linker.ld](https://github.com/muhammodnader-design/ndrOS/blob/main/boot/linker.ld).

## Architecture decision

**Adopted direction:** preserve the bootable i686 BIOS/Multiboot implementation as a legacy reference and develop the x86-64 kernel alongside it. Do not replace the legacy baseline until the new kernel reaches its own bootable milestones.

| Choice | Keep 32-bit BIOS/Multiboot as mainline | Move mainline to 64-bit x86 |
|---|---|---|
| Reuse now | Highest; current boot and shell remain immediately useful | Some conceptual and portable C reuse; low-level code must be redone |
| Memory ceiling and ABI | 32-bit address space; paging and user/kernel split are constrained | Modern x86-64 paging and ABI, practical path to a desktop target |
| Firmware/graphics path | BIOS and VGA text are convenient for the current demo | Limine offers BIOS first and UEFI later, plus framebuffer and memory-map requests |
| Learning cost | Smaller first steps | More boot, paging, ABI, and driver work up front |
| Recommendation | Preserve as legacy baseline and teaching target | New primary architecture, developed beside legacy |

**Implementation decisions:** start the 64-bit branch after L0 has a reproducible acceptance check. Use Limine x86-64, freestanding C11, small x86-64 assembly stubs, an ELF64 linker script, and a pinned compiler/linker toolchain. Use VirtualBox exclusively for VM boot and compatibility checks, BIOS first and UEFI later when serial and framebuffer output are stable. Do not introduce Rust or C++ during this transition. QEMU is intentionally excluded because the user does not want it installed or used. Limine's protocol specification documents its framebuffer and memory-map requests ([Limine protocol](https://github.com/limine-bootloader/limine-protocol/blob/trunk/PROTOCOL.md)).

## Tools and languages in this project

### Used for the current Windows build and release workflow

- **Windows + PowerShell:** host environment and the `build.bat` entry point.
- **MSYS2 UCRT64:** supplies the Unix-like shell and build environment for `build.sh`.
- **MSYS2 `base-devel`:** standard shell/build utilities used by the scripts.
- **Clang:** compiles freestanding C and assembly for the `i686-elf` target.
- **LLD (`ld.lld`):** links the 32-bit `elf_i386` kernel.
- **xorriso:** packages the BIOS bootable ISO.
- **Bundled Syslinux BIOS files:** `isolinux.bin`, `mboot.c32`, and required COM32 modules load the Multiboot kernel; their source and license are documented under `tools/syslinux/`.
- **VirtualBox:** boots and interactively checks the ISO as a 32-bit BIOS guest.
- **Git + GitHub CLI (`gh`):** source versioning, pushing, and GitHub release publishing. These are not required to compile the kernel.
- **C and x86 assembly:** current kernel, drivers, interrupt entry, and shell implementation languages.

### Planned for the 64-bit work, not part of today's build

- **Limine:** future x86-64 boot protocol/bootloader; pin a release and verify its license and hashes before adding it.
- **Clang + LLD targeting `x86_64-elf`:** future compiler/linker target, with exact flags documented when introduced.
- **VirtualBox:** remains the VM for BIOS/UEFI boot checks, console/serial inspection, and virtual disk testing.
- **C11 and x86-64 assembly:** future kernel implementation languages.
- **Host-side test scripts:** optional checks for pure parsers and memory-management code; keep them runnable on Windows/MSYS2.

**QEMU is not in the tool list or workflow.** The user explicitly does not want it installed or used, so all boot and device acceptance criteria in this roadmap use VirtualBox.

## Guiding design rules

1. Keep bootloader data behind an architecture-owned `boot_info` adapter. Copy and validate the memory map and framebuffer description early; never expose Limine structures to the memory manager, VFS, scheduler, or portable kernel interfaces.
2. Establish serial logging before enabling interrupts. Fail visibly: panic output includes reason, CPU state where safe, and a halt.
3. Separate portable code (`lib/`, shell parser, VFS interfaces) from `arch/x86/` and `drivers/`. Use fixed-width integer types and no hosted libc in the kernel.
4. Use a simple monolithic kernel first. Add user mode and process isolation only after memory management, exceptions, and syscalls are dependable.
5. Design test hooks alongside each subsystem. Provide a debug/test configuration or kernel test command for allocator/deallocator invariants, page mapping, filesystem operations, exception paths, and—once user mode exists—process isolation. Keep destructive tests opt-in and clearly separated from normal boot.
6. Make every milestone bootable and keep a short test script or checklist beside it. Implement one narrow vertical slice end to end.
7. Define ndrOS's own syscall ABI and shell behavior. Do not promise POSIX compatibility for 1.0; document any compatibility layer only if one is deliberately implemented later.
8. Prefer devices exposed by the configured VirtualBox guest, with stable documentation, over bare-metal hardware drivers for the 64-bit baseline. Retain PS/2/PIC work in the legacy branch as learning material.

## Phased roadmap

Durations are indicative part-time estimates, not promises. A phase is complete only when its acceptance checks pass on a clean build.

| Phase | Outcome and tasks | Dependencies / language and tools | Acceptance and milestone |
|---|---|---|---|
| 0. Baseline and stabilization (1–2 weeks) | Tag the known bootable 32-bit revision; write a clean setup/build/boot checklist; capture a known-good ISO; add `make` or a thin task wrapper around existing `build.sh`; split object names to avoid basename collisions; fix shell parser bounds and interrupt stub/frame correctness; mask unused PIC IRQs and acknowledge only delivered IRQs; replace misleading process/memory claims in docs. | Windows/MSYS2 UCRT64, Clang `i686-elf`, LLD, xorriso, bundled Syslinux BIOS files. C and x86 asm. | Clean checkout builds `kernel.elf` and ISO; VirtualBox reaches the shell; `help`, `echo`, `sys`, and keyboard input work; deliberate divide-by-zero and breakpoint produce a clear panic or safe diagnostic; README labels stubs accurately. **Milestone L0: legacy baseline frozen and reproducible.** |
| 1. 64-bit boot and diagnostics (2–3 weeks) | Add isolated `arch/x86_64/`, `boot/limine/`, new ELF64 linker script and kernel entry; request memory map and framebuffer; initialize serial COM1 and a minimal logger; clear screen/draw text to framebuffer; panic path; build both `ndros-legacy.iso` and `ndros64.iso`. | Limine protocol + binaries pinned to a known release/hash; Clang/LLD targeting `x86_64-elf`. C11 and assembly. | VirtualBox BIOS boots to ndrOS version/build banner on serial and display; boot metadata copied safely; malformed/missing optional framebuffer falls back to serial; panic halts with reason. **Milestone A1: 64-bit kernel shell prompt (initially diagnostic prompt).** |
| 2. Kernel foundation (3–5 weeks) | Add `memmap` normalization/reservations; physical page-frame allocator (bitmap initially); page-table mapping API and page-fault diagnostics; kernel heap with aligned alloc/free and canaries or debug checks; descriptor tables/TSS; exception stubs with normalized frames; timer interrupt with narrow handler; ring buffer for keyboard input; module boundaries and kernel assertions. | Phase 1. x86-64 architecture manuals and boot protocol. C + assembly. Host-side unit tests for pure memory-map/allocator logic where practical. | Alloc/free stress tests preserve invariants; reserved and non-usable frames are never allocated; map/unmap and intentional unmapped access produce expected page fault; keyboard input survives bursts; no interrupt handler prints or allocates; boot remains stable at 64/256/1024 MiB in VirtualBox. **Milestone A2: reliable interactive kernel.** |
| 3. Useful single-task CLI + RAM filesystem (3–5 weeks) | Move/rewrite shell as a portable module. Add tokenizer with quoted strings, bounded arguments, history only if memory safe, command status codes, `help`, `clear`, `echo`, `pwd`, `cd`, `ls`, `mkdir`, `cat`, `write`, `rm`, `sys`, `mem`, `reboot` (where supported). Implement a RAM filesystem and VFS node/operation interface; path normalization and error reporting. Keep shell commands honest about volatile storage. | Phase 2 heap, keyboard ring buffer, console. C11; host tests for parser/path/VFS pure functions. | Scripted command transcript verifies path semantics, quoting, empty files, overwrite/read/remove, invalid paths and capacity errors; filesystem contents persist across commands but correctly disappear after reboot. **Milestone A3: useful CLI with working volatile files.** |
| 4. Persistent block storage (4–8 weeks) | Add a block-device interface and a driver for a disk controller exposed by the configured VirtualBox guest; sector read/write with timeouts and bounds checks; partition parsing (start with a raw disk image or MBR/GPT as a bounded feature); implement a small documented filesystem (FAT32 read first, then optionally write; or a deliberately simple ndrFS format). Add mount table and flush semantics; disk image creation/format instructions. | Phase 3. VirtualBox disk/controller configuration and the chosen filesystem specification. C and architecture-specific device code. | Create a disposable VirtualBox disk image, format/mount, create nested directories, write/read binary and text files, reboot/remount, verify bytes; reject corrupt/out-of-range metadata without overwriting disk. **Milestone A4: persistent CLI OS.** |
| 5. User mode, executable loading, and scheduling (6–10 weeks) | Define syscall ABI and user/kernel transition; GDT/TSS and per-thread kernel stacks; ELF64 loader; one user process (`init`/shell) with isolated address space; wait/exit/yield; round-robin preemptive scheduler only after voluntary context switch works; terminal input/output syscalls; protect kernel pages and validate user pointers. | Phases 2–4; x86-64 ABI and ELF specifications. C, assembly for entry/context switch. Test user programs built with the same cross toolchain. | Two user tasks make progress under timer preemption; invalid user pointer and privileged instruction kill only the process; process exit reclaims pages; syscall boundary rejects malformed buffers. **Milestone A5: protected multitasking CLI.** |
| 6. Desktop-capable graphics (4–8 weeks) | Promote framebuffer console to graphics backend; pixel/rectangle/bitmap font primitives; input abstraction and mouse driver; event queue; simple window manager with movable windows, focus, close, and redraw; launch a graphical shell/terminal app from user mode; keep text console as recovery mode. | Phase 1 framebuffer, Phase 2 memory/input, Phase 5 user processes. C initially; no GPU acceleration. | VirtualBox graphical run at two resolutions; text remains readable; keyboard/mouse events route to focused window; redraw/occlusion does not corrupt framebuffer; switching to text/recovery works. **Milestone A6: usable graphical desktop prototype.** |
| 7. Polish, compatibility, and release (ongoing) | Add config/help/manual pages, installer or disk image workflow, crash logs, release images, smoke-test automation, dependency/version pinning, license inventory, architecture docs, issue labels, regression matrix, and clear feature status. Consider USB, networking, audio, SMP only after stable CLI+desktop. | Previous milestones. CI on a supported host; VirtualBox. | A new contributor follows docs from clean checkout; each release has checksums and a test log; smoke suite catches a deliberately broken boot or shell command. **Milestone A7: reproducible public alpha.** |

### What “capable CLI” means for the 1.0 target

ndrOS 1.0 should boot without a host OS, provide a stable shell, manage memory with protection, maintain persistent directories and files, launch independent user programs, and support at least cooperative/preemptive multitasking. A practical 1.0 can remain single-user and VM-first, with no networking, broad hardware support, package manager, or POSIX compatibility promise.

### What “desktop” means for the first graphical release

The first desktop is intentionally modest: framebuffer output, readable terminal, pointer and keyboard input, basic windows, focus, and a way to launch a terminal and settings/demo app. Do not promise compositing effects, GPU acceleration, broad graphics hardware support, or a rich application ecosystem until input, process isolation, storage, and redraw are stable.

## Immediate execution order

Start with **L0**. Do not begin the x86-64 redesign until the current 32-bit baseline can be rebuilt and checked predictably. After L0, proceed to A1, then A2; each stage must meet its acceptance criteria before the next begins.

## Practical first sprint: “baseline you can trust”

**Length:** 5 working sessions, about 6–10 hours total. **Scope:** legacy branch only; no new architecture or features beyond correctness and repeatability.

1. **Session 1 — Freeze and record.** Create a Git tag for the current bootable revision. Build from a clean checkout using `QUICKSTART.md`; save build output and hashes of `kernel.elf` and ISO in a sprint note. Record VM settings and exact shell commands that work.
2. **Session 2 — Repeatable build/run.** Document the VirtualBox VM profile, ISO attachment, serial output/log capture where available, and a recognizable boot success marker. Document required packages and versions. Do not install or invoke QEMU; the user does not want it.
3. **Session 3 — Interrupt safety.** Review `boot/entry.S`, `kernel/interrupt_stubs.S`, `kernel/interrupts.c`, and PIC setup. Normalize exception frames including CPU error codes; install safe handlers for all exceptions; avoid `printf` in IRQ context; mask unused IRQs and send EOI for handled IRQs. Confirm keyboard/timer still function.
4. **Session 4 — Shell safety and truthful status.** Bound-check command token and argument writes, handle leading/repeated whitespace, empty input, full buffers, unknown commands. Remove unused history pointer or implement a safe bounded character history later. Clarify help strings and README status for every incomplete command.
5. **Session 5 — Acceptance run and design note.** Perform a clean build; run the transcript below in VirtualBox; trigger a controlled exception; open a short architecture note describing the future `x86_64` tree and preserved legacy path. Review and commit the sprint as small changes.

### Sprint acceptance criteria

- Clean checkout plus documented MSYS2 packages produces the ISO without manual source edits.
- VirtualBox boots the image and emits a recognizable `ndrOS ready` marker on the console or serial log; the VM remains interactive for at least 5 minutes.
- Keyboard shell accepts: `help`, `echo ndrOS`, empty command, a line at maximum supported length, and an unknown command without memory corruption or reboot.
- `sys` output is identified as bootloader-reported memory and PIT-derived uptime; it does not claim allocator totals that are not measured.
- A controlled divide-by-zero (or deliberate test exception) produces a clear exception name and halts predictably; normal timer and keyboard IRQs continue working.
- Legacy build and boot instructions match actual output. No claims of functional persistent storage, process scheduling, or GUI remain unless demonstrated.
- Changes are split into reviewable commits: baseline/automation, interrupt correctness, shell safety/docs.

## Language and tool choices

| Area | Choice | Why / guardrail |
|---|---|---|
| Kernel, drivers, shell, VFS | C11 freestanding | Direct control and low toolchain burden; keep APIs small, use fixed-width types, compiler warnings as errors gradually, avoid undefined behavior. |
| Entry, interrupt, syscall/context-switch stubs | Small x86 Assembly files | Only for privileged transitions and register/stack setup; explain each ABI boundary in comments. |
| Boot | Current Multiboot/Syslinux for legacy; Limine protocol for x86-64 | Keep bootloader implementation external; copy boot metadata through an adapter. Pin versions and license notices. |
| Build | Existing Clang + LLD; add Make for targets and dependency tracking | Preserve the Windows MSYS2 flow. Avoid mixing host compiler outputs with kernel objects. |
| Debug/test | VirtualBox, VM console/serial logs, shell transcripts, and host-side tests for pure code | Validate boot and interaction in the user's chosen VM. Do not use QEMU; it is explicitly unwanted. |
| GUI | C framebuffer renderer first | Avoid GUI frameworks that assume a hosted OS. Use a bitmap font and simple immediate redraw before a compositor. |
| Documentation | Markdown, architecture decisions (ADRs), command transcripts | Keep feature claims verifiable and onboarding reproducible. |

Rust is a possible later experiment, but migrating languages while the boot, allocator, and ABI are changing would add risk without directly advancing the CLI/desktop milestones. C++ likewise is not needed for this plan. Python may be used for host-side image generation, smoke-test orchestration, and test fixtures, never in the kernel.

## Hybrid workflow: user and AI responsibilities

**AI-assisted task size:** do not ask Codex to implement an entire roadmap stage in one prompt. Give it one milestone slice and one subsystem at a time, with explicit acceptance criteria. Require a short explanation of architectural choices, invariants, files changed, failure cases, and test results before moving to the next subsystem.

**You lead** the review and learning: make sure you can explain the code and state transitions, including when AI writes the first version. Build and boot each accepted change, inspect its diff, and ask for revisions when the result does not meet the stated criteria.

**Use AI for** unfamiliar cross-cutting work such as exception frame normalization, page-table review, ELF loading, syscall entry, and driver debugging. Keep each task small and reviewable. Do not accept generated code solely because it compiles; require the planned checks and a clear explanation of failure behavior.

**Suggested issue template:** Objective; current behavior and source files; non-goals; interface/invariants; implementation steps; build/run command; expected serial or shell output; failure cases; acceptance checklist. One issue should fit in one or two review sessions.

**Definition of done for every feature:** builds from clean state; boots on its target in VirtualBox; negative/error cases are checked; feature status/docs updated; no unrelated redesign; commits are small enough to revert; VirtualBox console/serial transcript or host-side test output attached to the issue.

## Risks and sequencing notes

- **Too many unfinished architectures:** keep only the legacy build and one x86-64 mainline; do not add ARM/RISC-V until a 1.0 CLI exists.
- **Driver scope creep:** start with the simplest disk controller exposed by the configured VirtualBox guest; defer real hardware support.
- **False memory accounting:** distinguish bootloader memory map, allocated pages, heap bytes, and unavailable totals. Never infer free RAM from total RAM minus a fixed first MiB.
- **Interrupt corruption:** centralize assembly/C frame layout and test exceptions before enabling timer-driven scheduling.
- **Filesystem data loss:** all storage development uses disposable disk images and corruption tests; version the on-disk format.
- **GUI before kernel foundation:** the framebuffer can be an early visual milestone, but windows and applications depend on event handling, memory, and user-mode boundaries.
- **Test burden:** do not wait for hardware breadth. Automate boot, shell transcripts, exception paths, memory invariants, and filesystem persistence early.

## Source references

### ndrOS source reviewed

- [Repository README](https://github.com/muhammodnader-design/ndrOS/blob/main/README.md)
- [Build and boot guide](https://github.com/muhammodnader-design/ndrOS/blob/main/QUICKSTART.md)
- [Build script](https://github.com/muhammodnader-design/ndrOS/blob/main/build.sh)
- [Kernel initialization and memory/process placeholders](https://github.com/muhammodnader-design/ndrOS/blob/main/kernel/kernel.c)
- [Interrupt setup](https://github.com/muhammodnader-design/ndrOS/blob/main/kernel/interrupts.c)
- [PIC initialization](https://github.com/muhammodnader-design/ndrOS/blob/main/kernel/pic.c)
- [Shell and command table](https://github.com/muhammodnader-design/ndrOS/blob/main/bin/shell.c)
- [VFS/filesystem stubs](https://github.com/muhammodnader-design/ndrOS/blob/main/fs/filesystem.c)
- [32-bit linker script](https://github.com/muhammodnader-design/ndrOS/blob/main/boot/linker.ld)

### Protocols and tools

- [Limine bootloader](https://github.com/limine-bootloader/limine)
- [Limine protocol specification](https://github.com/limine-bootloader/limine-protocol/blob/trunk/PROTOCOL.md)
- [ELF specification (System V ABI)](https://refspecs.linuxfoundation.org/elf/elf.pdf)

## First three concrete milestones

1. **L0 — Trusted legacy baseline (start here):** tag the working i686 revision; prove a clean MSYS2 build; document the VirtualBox BIOS profile and known-good ISO; correct interrupt/exception frames and IRQ handling; bound-check shell parsing; update feature claims. **Acceptance:** clean checkout builds, VirtualBox reaches an interactive shell, core commands and keyboard work, and deliberate exceptions produce predictable diagnostics.
2. **A1 — 64-bit bootable kernel:** add the isolated Limine entry and ELF64 build; initialize serial logging; display framebuffer text; validate and copy boot information into kernel-owned types; add a panic path. **Acceptance:** VirtualBox BIOS boots to visible/serial version output, missing optional framebuffer still leaves serial diagnostics, and malformed boot metadata fails safely.
3. **A2 — Kernel foundation:** implement and test the physical allocator, paging API, kernel heap, robust exception handling, and interrupt-safe keyboard input. Add test/debug hooks for allocation and mapping invariants. **Acceptance:** reserved frames are never allocated, map/unmap and deliberate page faults behave predictably, allocator checks pass, and keyboard/timer operation remains stable.

Only after A2 should ndrOS spend significant effort on persistent storage or a window manager. This ordering delivers visible progress without letting the GUI goal displace the foundations it needs.
