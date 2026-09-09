/*
 * ndrOS Makefile
 * Build system for ndrOS kernel and utilities
 */

# Compiler and tools
CC = gcc
AS = as
LD = ld
CFLAGS = -Wall -Wextra -O2 -fno-builtin -nostdinc -m32
ASFLAGS = -32
LDFLAGS = -m elf_i386

# Directories
BOOT_DIR = boot
KERNEL_DIR = kernel
DRIVERS_DIR = drivers
BIN_DIR = bin
FS_DIR = fs
GUI_DIR = gui
BUILD_DIR = build
LIB_DIR = lib

# Source files
BOOT_SRC = $(BOOT_DIR)/bootloader.asm $(BOOT_DIR)/stage2.asm
KERNEL_SRC = $(KERNEL_DIR)/kernel.c
DRIVER_SRC = $(DRIVERS_DIR)/vbe_driver.c $(DRIVERS_DIR)/disk_driver.c
SHELL_SRC = $(BIN_DIR)/shell.c
GUI_SRC = $(GUI_DIR)/gui_manager.c
FS_SRC = $(FS_DIR)/filesystem.c

# Object files
BOOT_OBJ = $(BUILD_DIR)/bootloader.o $(BUILD_DIR)/stage2.o
KERNEL_OBJ = $(BUILD_DIR)/kernel.o
DRIVER_OBJ = $(BUILD_DIR)/vbe_driver.o $(BUILD_DIR)/disk_driver.o
SHELL_OBJ = $(BUILD_DIR)/shell.o
GUI_OBJ = $(BUILD_DIR)/gui_manager.o
FS_OBJ = $(BUILD_DIR)/filesystem.o

# Output files
KERNEL_BIN = $(BUILD_DIR)/kernel.elf
IMAGE = $(BUILD_DIR)/ndros.bin

# Build targets
.PHONY: all clean kernel boot iso wim

all: kernel

kernel: $(KERNEL_BIN)

boot: $(BOOT_OBJ)

$(BUILD_DIR)/bootloader.o: $(BOOT_DIR)/bootloader.asm
	nasm -f elf -o $@ $<

$(BUILD_DIR)/stage2.o: $(BOOT_DIR)/stage2.asm
	nasm -f elf -o $@ $<

$(BUILD_DIR)/kernel.o: $(KERNEL_DIR)/kernel.c
	$(CC) $(CFLAGS) -c -o $@ $<

$(BUILD_DIR)/vbe_driver.o: $(DRIVERS_DIR)/vbe_driver.c
	$(CC) $(CFLAGS) -c -o $@ $<

$(BUILD_DIR)/disk_driver.o: $(DRIVERS_DIR)/disk_driver.c
	$(CC) $(CFLAGS) -c -o $@ $<

$(BUILD_DIR)/shell.o: $(BIN_DIR)/shell.c
	$(CC) $(CFLAGS) -c -o $@ $<

$(BUILD_DIR)/gui_manager.o: $(GUI_DIR)/gui_manager.c
	$(CC) $(CFLAGS) -c -o $@ $<

$(BUILD_DIR)/filesystem.o: $(FS_DIR)/filesystem.c
	$(CC) $(CFLAGS) -c -o $@ $<

$(KERNEL_BIN): $(KERNEL_OBJ) $(DRIVER_OBJ) $(SHELL_OBJ) $(GUI_OBJ) $(FS_OBJ)
	$(LD) $(LDFLAGS) -o $@ $^

iso: kernel
	mkdir -p iso_root/boot
	cp $(KERNEL_BIN) iso_root/boot/
	cp $(BOOT_OBJ) iso_root/boot/
	grub-mkiso -o $(BUILD_DIR)/ndros.iso iso_root/

wim:
	echo "Creating WIM file..."
	wimlib-imagex capture $(BUILD_DIR)/ $(BUILD_DIR)/ndros.wim "ndrOS" --compress=maximum

clean:
	rm -rf $(BUILD_DIR)/*
	rm -rf iso_root/

help:
	@echo "ndrOS Build System"
	@echo "=================="
	@echo "make          - Build kernel"
	@echo "make iso      - Create ISO image"
	@echo "make wim      - Create WIM image"
	@echo "make clean    - Remove build files"
