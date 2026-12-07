# Linux inspirations

**Status:** research note. Linux is a library of engineering lessons for
ndrOS, not a specification.

## Rule

> Borrow the *idea*, not the complexity.

Every item here is a reference. ndrOS may need a VFS without Linux's inode
locking, or a scheduler without CFS. Before implementing anything, check that
it solves a real gap in ndrOS's current design.

## Adopt

Ideas worth incorporating into ndrOS's architecture, roughly in order.

1. **Memblock-style early allocator** (`mm/memblock.c`) - reserve/allocate by
   range before paging exists. First A2 slice; it is the tool needed to map
   the APIC page and build our own page tables.
2. **Kernel logging ring buffer** (`kernel/printk/`) - bounded log, levels,
   `dmesg`-style readback, survives a crash for post-mortem inspection.
3. **Initcall ordering** (`init/main.c`) - ordered arrays of init functions
   (`early`, `subsys`, `device`) instead of a hand-ordered `kmain`.
4. **TSS + IST** - dedicated stacks for double fault and NMI so exception
   handling survives a broken kernel stack.
5. **VFS layering** (`fs/`) - superblock/node/name/file separation, even in a
   simplified form.
6. **Kernel assertions and panic discipline** (`BUG_ON`, `WARN_ON`,
   `panic`) - distinguish warn-and-continue from stop-the-world.

## Study

Understand before implementing; these are A2-A5 topics.

- **Buddy allocator** (`mm/page_alloc.c`) - orders, coalescing, fragmentation.
- **Slab/SLUB** (`mm/slub.c`) - object caches, canaries, redzones.
- **Per-CPU data** (`arch/x86/entry/`, `include/linux/percpu.h`) - GS-based
  `current`, per-CPU caches.
- **ELF loading** (`fs/binfmt_elf.c`) - validation checklist for segments,
  BSS, entry, stack setup.
- **Process scheduling** (`kernel/sched/`) - task states, run queues,
  preemption points; steal concepts, not CFS.
- **PCI device model** (`drivers/pci/`) - bus/driver/device, probe/remove,
  resources.
- **Page cache** (`mm/filemap.c`) - caching disk pages by inode+offset.

## Later

Deliberately deferred; they add no value before the CLI, storage, and user
mode exist.

- Copy-on-write and demand paging
- Signals
- RCU
- Namespaces
- cgroups
- Network stack
- Kernel module loading

## Observability subsystem

A cross-cutting goal that ties the "adopt" list to a user-facing experience.
The shell should eventually expose:

```
ndros64> sys
Kernel Information
------------------
Architecture: x86_64
Memory:       256 MB
CPU:          1
Paging:       Enabled
Interrupts:   Enabled
Uptime:       00:04:32

ndros64> mem
Physical Memory
---------------
Total:        256 MB
Used:         18 MB
Free:         238 MB
Allocations:  142

ndros64> dmesg
[INFO] Memory manager initialized
[INFO] Interrupt subsystem ready
[INFO] Scheduler initialized
```

This gives logging, memory statistics, and a subsystem registry a concrete
reason to exist, and it makes kernel internals inspectable from the shell.
`sys` and `mem` exist in a basic form today; `dmesg` needs the log ring
buffer.

## First implementation candidates

| Priority | Feature | Why | Check before starting |
|---|---|---|---|
| 1 | Early memory allocator | Memory-management foundation | Confirm it solves a real gap in the boot/memory design |
| 2 | Kernel logging | Debugging leverage | Tie it to `dmesg` and the panic path |
| 3 | TSS + IST | Exception reliability | Needs IDT work in A2 |
| 4 | Initcall system | Manageable initialization | Only once kmain has enough callers to justify it |
| 5 | VFS foundations | Future filesystem architecture | Do it with A3, not before |

## What not to copy

Locking strategies, reclaim, NUMA, RCU, the module loader, and the full
scheduler are all clever and all premature. The roadmap rule - one narrow
vertical slice at a time - is the filter.

## Source pointers

- `mm/memblock.c`, `mm/page_alloc.c`, `mm/slub.c`, `mm/filemap.c`
- `arch/x86/entry/entry_64.S`, `arch/x86/kernel/`
- `kernel/fork.c`, `kernel/sched/`, `fs/binfmt_elf.c`, `fs/`
- `kernel/printk/`, `init/main.c`, `lib/vsprintf.c`
- Documentation under `Documentation/core-api/` and `Documentation/mm/`
