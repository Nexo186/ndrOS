# Interrupt model

**Status:** implemented for exceptions and IRQ plumbing; interrupt-driven
device input is blocked on A2 paging.

## Machine state at entry (x86-64, Limine)

- `CS = 0x28`, `DS/ES/SS = 0x30`, flat 64-bit segments.
- `IF = 0`, IDT undefined, no TSS. The kernel must install its own IDT.
- Limine leaves the page tables active; the kernel runs in the top 2 GiB.

## Current implementation

Files: `arch/x86_64/interrupts.c`, `arch/x86_64/interrupt_stubs.S`,
`arch/x86_64/pic.c`, `arch/x86_64/pit.c`.

- 256-entry IDT of 64-bit interrupt gates (`type_attr = 0x8E`, selector
  `0x28`). Every vector starts at a safe stop stub; vectors 0-31 get dedicated
  exception stubs and 32-47 get IRQ stubs.
- Exception stubs normalize the frame: a vector and an error code are always
  on the stack (a dummy zero when the CPU does not push one), followed by the
  full register set and the iret frame.
- Exceptions are fatal. The handler prints name, vector, error code, RIP, CS,
  RFLAGS, registers, and CR2 for page faults, then halts. A recursion guard
  prevents a fault inside the dump from looping.
- IRQ stubs save registers, call the C dispatcher, send EOI, then restore the
  interrupted context. **EOI must run before restoring registers**: the EOI
  code clobbers caller-saved registers, and in the 32-bit kernel that bug
  froze the shell inside the VGA scroll loop.
- The 8259 PIC is remapped to vectors 32-47. Only IRQ0 (PIT) and IRQ1
  (keyboard) are unmasked. Spurious IRQ7/IRQ15 are detected via the in-service
  register and not acknowledged.
- The PIT runs at 100 Hz.
- The PS/2 keyboard driver has an IRQ1 handler and a single-producer /
  single-consumer ring buffer.

## Why input is polled right now

With VirtualBox's default APIC and I/O APIC enabled:

- `IA32_APIC_BASE` reports the LAPIC enabled (`0xFEE00900`).
- The PIC shows IRQ0 pending (`IRR=1`) but never in service (`ISR=0`) - the
  interrupt is never delivered to the CPU.
- The LAPIC/IOAPIC MMIO pages (`0xFEE00000`, `0xFEC00000`) are plain reserved
  memory and are not mapped in the HHDM, so `LINT0`, `TPR`, or I/O APIC
  redirection entries cannot be programmed.
- Clearing the LAPIC enable bit via MSR did not change delivery.

Until A2 owns page tables and can map those pages, the shell polls the
keyboard controller. The IRQ path remains installed and safe to mix in.

## Planned work

- A2: TSS + IST entries for double fault/NMI, map and configure the APIC,
  switch keyboard and timer back to interrupt-driven operation, real `hlt`
  idle, timer-based uptime.
- A5: syscall entry (`SYSCALL`/`SYSRET` or `int`), user/kernel transitions,
  per-thread kernel stacks.
- UART RX interrupt once serial input matters more than polling.

## Test hooks

- `crash div0|breakpoint|opcode|gp` from the shell: verified dumps for div0
  and gp (error code `0xFFFC` for an out-of-GDT selector).
- Deliberate page-fault probe during the APIC investigation produced a correct
  CR2/RIP dump.
- Long-running keyboard and shell stability check (five minutes in the legacy
  acceptance run; repeat for 64-bit once IRQs work).
- Spurious IRQ handling: hard to force in VirtualBox; code-reviewed.

## Design stance

Interrupt handlers stay narrow: acknowledge the device, move data, set a flag.
No printing and no allocation inside IRQ context once more than the current
diagnostics exist. Long work belongs in the main loop.
