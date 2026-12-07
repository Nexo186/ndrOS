# Process model

**Status:** not implemented. This document records the intended A5 design so
earlier subsystems (memory, interrupts, VFS) leave room for it.

## Current state

ndrOS is a single-threaded monolithic kernel. The shell runs in kernel mode on
the boot CPU. There is no scheduler, no user mode, and no task structure. The
legacy 32-bit kernel has a placeholder process table and `kmalloc`/`kfree` that
are not real allocators; they are documented as placeholders and are not being
ported.

## Goals for A5

- One user process at a time initially: an `init` process that runs the shell.
- Kernel threads for future background work and an idle task.
- A stable ndrOS syscall ABI, defined by ndrOS, not POSIX.
- Round-robin scheduling first; preemption only after voluntary yielding
  works.
- ELF64 loading into an isolated address space.
- Process creation/exit/wait semantics, and a terminal for stdin/stdout.

## Core concepts

### Task vs thread

Separate the address space (process) from the execution context (thread):

```
process: address space, file descriptor table, exit state
thread:  kernel stack, saved registers, scheduling state, process pointer
```

A first implementation can have exactly one thread per process.

### Current task

`current` points at the running thread. On x86-64 it can live in per-CPU
storage addressed through the GS base; even with one CPU this keeps the
interface ready for SMP without globals. The TSS `RSP0` field points at the
current thread's kernel stack for ring transitions.

### States

```
READY -> RUNNING -> (READY | BLOCKED | DEAD)
BLOCKED -> READY   (wakeup)
```

### Context switch

A small assembly routine saves callee-saved registers, swaps stacks, and
returns into the next thread. The timer IRQ (or an explicit yield) sets a
"reschedule" flag; the switch happens at a safe point, never in the middle of
the IRQ handler's own bookkeeping.

### Address spaces

- Kernel pages are shared and mapped in every address space.
- User pages are per-process, with the kernel protected (user bit clear).
- User pointers are validated at the syscall boundary.

### Syscall ABI

Defined by ndrOS. A reasonable start: number in a register, arguments in
registers, return value plus error number. The ABI is documented before it is
implemented, and its table lives in one place.

### ELF loading

Parse ELF64 headers, validate, map `PT_LOAD` segments with correct flags,
handle BSS, pick the entry point. Linux's `fs/binfmt_elf.c` is readable
reference material for the validation checklist, not for the code.

## Non-goals for the first pass

- SMP
- Signals (maybe a minimal SIGINT much later)
- Multiple address spaces at once
- Priority or fair-share scheduling
- Namespaces, cgroups, RCU, or anything container-like

## Test hooks

- Two kernel threads make progress under round-robin scheduling.
- Invalid user pointer and privileged instruction kill only the process.
- Process exit reclaims its pages and kernel stack.
- Malformed ELF is rejected without mapping anything.
- Syscall boundary rejects oversized/invalid buffers.

## Inspiration

Linux's split between `task_struct` and `thread_info`, its `fork`/`exec`/`wait`
model, and its per-CPU `current` are worth studying. ndrOS deliberately starts
smaller. See [../research/linux-inspirations.md](../research/linux-inspirations.md).
