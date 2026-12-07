# Memory management

**Status:** design document for A2. Today the 64-bit kernel does not own memory
management; it only reports what the bootloader provided.

## Current state

- Limine owns the page tables. The kernel runs in the top 2 GiB
  (`0xffffffff80000000`) with `-mcmodel=kernel`.
- The HHDM is available at `0xffff800000000000` (offset is copied into
  `boot_info_t`).
- `arch/x86_64/boot_info.c` validates the protocol revision and copies
  framebuffer, HHDM, bootloader strings, and memory-map **statistics**
  (entry count, usable bytes, total bytes).
- The memory-map **entries themselves are not yet copied or normalized**.
  `boot_info_dump_memmap()` prints them on demand for debugging.
- There is no physical frame allocator, no kernel heap, and no map/unmap API.
- The APIC and I/O APIC MMIO pages are plain reserved memory, not mapped in
  the HHDM. That is why interrupt delivery is blocked and the keyboard is
  polled (see [interrupt-model.md](interrupt-model.md)).

## Honest accounting rules

Different numbers must never be conflated:

| Number | Meaning | Source |
|---|---|---|
| Bootloader-reported usable | RAM the firmware/bootloader says is usable | Limine memory map |
| Described total | Sum of every memory-map entry | Limine memory map |
| Owned by the kernel | Frames the kernel allocator manages | A2 allocator |
| Allocated | Frames currently handed out | A2 allocator |
| Heap used | Bytes in the kernel heap | A2 heap |

`sys`/`mem` must label each number with where it came from. Never infer free
RAM from total minus a fixed first MiB.

## A2 plan

### 1. Boot information

- Copy the memory map into a fixed kernel-owned array (bounded; fail loudly if
  it does not fit).
- Normalize Limine types into `USABLE`, `RESERVED`, `ACPI_RECLAIMABLE`,
  `ACPI_NVS`, `BAD`, `BOOTLOADER_RECLAIMABLE`, `KERNEL_AND_MODULES`,
  `FRAMEBUFFER`.
- Reserve the kernel image, the bootloader's own regions (until reclaim),
  the framebuffer, and any module ranges.

### 2. Early allocator (memblock-style)

A reserve/allocate-by-range allocator that runs before paging is owned:

- `early_reserve(base, size)`
- `early_alloc(size, align)` - first fit from usable ranges
- `early_free` is not needed; memory is handed to the real allocator later

Used for page-table pages, the APIC/IOAPIC mappings, and boot-info copies.
This is the first A2 slice. It must be justified by an actual need: the
immediate one is mapping the APIC page and building our own page tables.

### 3. Page tables

- Take over CR3 with our own PML4.
- Map the kernel image, the HHDM, the framebuffer, and required MMIO.
- API: `map_page(virt, phys, flags)`, `unmap_page(virt)`,
  `map_range(...)`, `translate(virt)`.
- Flags: present, writable, user, write-through, cache-disable, global, NX.
- Keep the APIC page (and later IOAPIC) in a small fixmap-style region with
  cache-disable set.

### 4. Physical frame allocator

- Bitmap allocator first (simple, testable, audit-friendly).
- Track usable frames only; reserved and non-usable frames are never handed
  out.
- Evaluate a buddy allocator later if fragmentation or speed demands it.

### 5. Kernel heap

- Aligned alloc/free with size headers, debug canaries, and double-free
  detection.
- Slab caches can come later once object churn is measurable.

### 6. Page fault policy

- Today: any fault is fatal and dumps RIP/CR2/registers.
- A2 keeps diagnostics but structures the handler so it can later fix up
  demand-paging and copy-on-write faults instead of always panicking.

## Test hooks

- Alloc/free stress: every allocated frame was free, every freed frame was
  allocated; reserved frames are never returned.
- Map/unmap round trip plus an intentional access to an unmapped page that
  produces the expected fault dump.
- Boot stability at 64, 256, and 1024 MiB of VM RAM.
- Heap canary checks after shell activity.

## Inspiration, not specification

Linux's `mm/memblock.c`, `mm/page_alloc.c`, and `mm/slub.c` are excellent
study material for the *ideas* (early reserve/alloc, buddy orders, per-object
caches). ndrOS does not inherit their locking, NUMA, or reclaim machinery.
See [../research/linux-inspirations.md](../research/linux-inspirations.md).
