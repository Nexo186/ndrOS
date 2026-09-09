ndrOS Development Reference
===========================

API Reference
=============

Kernel API
----------

Memory Management:
  void *kmalloc(size_t size)      - Allocate kernel memory
  void kfree(void *ptr)             - Free kernel memory
  void memory_init(void)            - Initialize memory subsystem

Process Management:
  uint32_t process_create(const char *name, void *entry_point)
                                    - Create new process
  void process_yield(void)          - Yield CPU to next process

Device Drivers
--------------

VBE Graphics:
  int vbe_init(void)                - Initialize VBE
  int vbe_set_mode(uint16_t mode)   - Set graphics mode
  void vbe_fill_screen(uint32_t color)
                                    - Fill screen with color
  void vbe_put_pixel(uint16_t x, uint16_t y, uint32_t color)
                                    - Draw pixel

Disk I/O:
  int disk_init(void)               - Initialize disk
  int disk_read(uint32_t lba, uint16_t count, void *buffer)
                                    - Read sectors
  int disk_write(uint32_t lba, uint16_t count, const void *buffer)
                                    - Write sectors

Keyboard:
  void keyboard_controller_init(void)
                                    - Initialize keyboard
  void keyboard_interrupt_handler(void)
                                    - Handle keyboard input

Timer:
  void pit_initialize(uint32_t frequency)
                                    - Initialize PIT
  uint32_t timer_get_ticks(void)    - Get system ticks
  void timer_sleep(uint32_t ms)     - Sleep milliseconds

GUI API
-------

Window Management:
  uint32_t window_create(const char *title, int x, int y, 
                         int width, int height)
                                    - Create window
  void window_show(uint32_t win_id) - Show window
  void window_hide(uint32_t win_id) - Hide window
  void window_close(uint32_t win_id)- Close window

Drawing Primitives:
  void draw_pixel(int x, int y, uint32_t color)
                                    - Draw single pixel
  void draw_rectangle(int x, int y, int width, int height, uint32_t color)
                                    - Draw rectangle outline
  void draw_filled_rectangle(int x, int y, int width, int height, uint32_t color)
                                    - Fill rectangle

File System API
---------------

File Operations:
  int fs_create(const char *filename, uint32_t mode)
                                    - Create file
  file_handle_t *fs_open(const char *filename, int mode)
                                    - Open file
  int fs_close(file_handle_t *handle)
                                    - Close file
  int fs_read(file_handle_t *handle, void *buffer, uint32_t size)
                                    - Read file
  int fs_write(file_handle_t *handle, const void *buffer, uint32_t size)
                                    - Write file

Directory Operations:
  int fs_mkdir(const char *path)    - Create directory
  int fs_list_dir(const char *path, file_entry_t *entries, int max_entries)
                                    - List directory

Shell API
---------

Command Execution:
  int execute_command(const char *input)
                                    - Execute shell command
  int read_line(char *buffer, int max_length)
                                    - Read command line

Built-in Commands:
  help     - Show command help
  clear    - Clear screen
  echo     - Print text
  ls       - List files
  mkdir    - Create directory
  cd       - Change directory
  pwd      - Print working directory
  cat      - Show file
  sys      - System info
  gui      - Start GUI
  shutdown - Power off

Compiler Macros
================

Memory Access:
  outb(port, val)     - Write byte to I/O port
  inb(port)           - Read byte from I/O port
  outw(port, val)     - Write word to I/O port
  inw(port)           - Read word from I/O port

Interrupt Control:
  cli()               - Disable interrupts
  sti()               - Enable interrupts
  hlt()               - Halt CPU

Data Types
==========

Basic Types:
  uint8_t   - Unsigned 8-bit integer
  uint16_t  - Unsigned 16-bit integer
  uint32_t  - Unsigned 32-bit integer
  int       - Signed integer
  char      - Character

Structures:
  process_t           - Process control block
  inode_t             - File inode
  file_handle_t       - Open file handle
  window_t            - GUI window
  widget_t            - GUI widget

Memory Layout
=============

0x00000000:  Real Mode IVT (1 KB)
0x00001000:  BIOS Data Area
0x00007E00:  Bootloader (1 KB)
0x00010000:  Stage 2 Bootloader
0x00100000:  Kernel Base (KERNEL_BASE)
0x00200000:  Kernel Heap
0x08000000:  User Space
0xE0000000:  Framebuffer (Graphics Memory)
0xFFFE0000:  System ROM

Compilation Flags
=================

GCC Compilation:
  -m32                - Generate 32-bit code
  -fno-builtin        - Disable built-in functions
  -nostdinc           - Don't search standard include paths
  -Wall -Wextra       - Enable warnings
  -O2                 - Optimize for speed
  -g                  - Include debug symbols

Assembly:
  -f elf              - ELF output format
  -f bin              - Binary (no headers)
  -f obj              - Object file

Linking:
  -m elf_i386         - 32-bit ELF target
  -Ttext 0x100000     - Set text section base
  -nostdlib           - Don't link standard library

Common Defines
==============

Architecture:
  #define ARCH_X86_32 1

Memory:
  #define KERNEL_BASE 0x100000
  #define USER_SPACE_BASE 0x400000
  #define PAGE_SIZE 4096

Device I/O:
  #define PIT_BASE_FREQUENCY 1193182
  #define VGA_TEXT_WIDTH 80
  #define VGA_TEXT_HEIGHT 25

Interrupts:
  #define IRQ_TIMER 0
  #define IRQ_KEYBOARD 1
  #define IRQ_CASCADE 2

Colors (RGB):
  0x000000 - Black
  0xFFFFFF - White
  0xFF0000 - Red
  0x00FF00 - Green
  0x0000FF - Blue
  0x0062B8 - Windows Blue

Debugging Techniques
====================

Print Debugging:
  printf("Variable: %d\n", var);
  printf("Hex: 0x%x\n", value);
  printf("String: %s\n", str);

Memory Dumps:
  Print memory contents for analysis
  Check register states

Breakpoint Support:
  int 3               - Breakpoint instruction
  Allows debugger attachment

Serial Console:
  Use serial port for debug output
  Useful when display unavailable

Best Practices
==============

1. Always check return values from functions
2. Use meaningful variable names
3. Add comments for complex logic
4. Test individual drivers independently
5. Verify memory allocations succeed
6. Handle edge cases and errors
7. Document API changes
8. Use consistent coding style
9. Test in VM before deployment
10. Keep source under version control

Performance Optimization
========================

Memory:
  - Minimize allocations
  - Use stack when possible
  - Pre-allocate buffers

CPU:
  - Avoid busy-waiting
  - Use HLT instruction
  - Optimize loops

I/O:
  - Batch disk operations
  - Cache frequently accessed data
  - Use DMA if available

Troubleshooting Guide
====================

Compilation Errors:
  - Check include paths
  - Verify library dependencies
  - Review compiler flags
  - Check for typos in code

Runtime Errors:
  - Use printf debugging
  - Check memory allocation
  - Verify I/O port addresses
  - Test drivers independently

Boot Failures:
  - Verify bootloader signature
  - Check kernel memory layout
  - Test segment descriptors
  - Review IDT configuration

Project Roadmap
===============

Current (v1.0):
  ✓ Bootloader
  ✓ Kernel
  ✓ Basic drivers
  ✓ GUI framework
  ✓ Shell

Planned (v1.1):
  - Improved file system (FAT32 support)
  - Network stack
  - USB support
  - More file types

Future (v2.0):
  - SMP support
  - UEFI boot
  - 64-bit mode
  - Advanced scheduling
  - Virtual memory

References & Resources
=====================

x86 Architecture:
  Intel SDM Vol 1,2,3
  AMD 64-bit Architecture

Bootloader:
  Boot Camp on HDD
  Multiboot Specification

Kernel Development:
  xv6 kernel source
  Linux kernel source (reference)

Documentation:
  See individual source files for detailed comments
  README.md for project overview
  DEPLOYMENT.md for testing guide

Conclusion
==========

This reference covers the essential APIs and techniques for developing 
ndrOS. Refer to source code comments for detailed implementation specifics 
and additional examples.

All source files are well-commented and serve as additional documentation.
