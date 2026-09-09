#!/bin/bash

# ndrOS Build and WIM Creation Script
# This script compiles the OS and creates a WIM file for VM deployment

set -e

echo "================================"
echo "  ndrOS Build System"
echo "================================"
echo ""

# Configuration
OS_NAME="ndrOS"
VERSION="1.0.0"
BUILD_DIR="build"
DIST_DIR="dist"
WIM_FILE="$BUILD_DIR/ndros.wim"
ISO_FILE="$BUILD_DIR/ndros.iso"

# Create directories
mkdir -p $BUILD_DIR
mkdir -p $DIST_DIR

echo "[1/5] Cleaning previous builds..."
rm -rf $BUILD_DIR/*

echo "[2/5] Assembling bootloader..."
nasm -f bin -o $BUILD_DIR/bootloader.bin boot/bootloader.asm
nasm -f bin -o $BUILD_DIR/stage2.bin boot/stage2.asm

echo "[3/5] Compiling kernel and drivers..."
gcc -Wall -Wextra -O2 -fno-builtin -ffreestanding -m32 -c kernel/kernel.c -o $BUILD_DIR/kernel.o
gcc -Wall -Wextra -O2 -fno-builtin -ffreestanding -m32 -c kernel/interrupts.c -o $BUILD_DIR/interrupts.o
gcc -Wall -Wextra -O2 -fno-builtin -ffreestanding -m32 -c kernel/pic.c -o $BUILD_DIR/pic.o
gcc -Wall -Wextra -O2 -fno-builtin -ffreestanding -m32 -c drivers/vbe_driver.c -o $BUILD_DIR/vbe_driver.o
gcc -Wall -Wextra -O2 -fno-builtin -ffreestanding -m32 -c drivers/disk_driver.c -o $BUILD_DIR/disk_driver.o
gcc -Wall -Wextra -O2 -fno-builtin -ffreestanding -m32 -c drivers/keyboard_driver.c -o $BUILD_DIR/keyboard_driver.o
gcc -Wall -Wextra -O2 -fno-builtin -ffreestanding -m32 -c drivers/timer_driver.c -o $BUILD_DIR/timer_driver.o
gcc -Wall -Wextra -O2 -fno-builtin -ffreestanding -m32 -c drivers/video_driver.c -o $BUILD_DIR/video_driver.o
gcc -Wall -Wextra -O2 -fno-builtin -ffreestanding -m32 -c bin/shell.c -o $BUILD_DIR/shell.o
gcc -Wall -Wextra -O2 -fno-builtin -ffreestanding -m32 -c gui/gui_manager.c -o $BUILD_DIR/gui_manager.o
gcc -Wall -Wextra -O2 -fno-builtin -ffreestanding -m32 -c fs/filesystem.c -o $BUILD_DIR/filesystem.o

echo "[4/5] Linking kernel..."
ld -m elf_i386 -o $BUILD_DIR/kernel.elf $BUILD_DIR/*.o

echo "[5/5] Creating WIM image..."
# Create WIM file structure
mkdir -p $BUILD_DIR/wim_root/boot
mkdir -p $BUILD_DIR/wim_root/kernel
mkdir -p $BUILD_DIR/wim_root/drivers
mkdir -p $BUILD_DIR/wim_root/bin
mkdir -p $BUILD_DIR/wim_root/etc
mkdir -p $BUILD_DIR/wim_root/gui
mkdir -p $BUILD_DIR/wim_root/fs

# Copy build artifacts
cp $BUILD_DIR/kernel.elf $BUILD_DIR/wim_root/boot/
cp $BUILD_DIR/bootloader.bin $BUILD_DIR/wim_root/boot/
cp $BUILD_DIR/stage2.bin $BUILD_DIR/wim_root/boot/
cp -r drivers/* $BUILD_DIR/wim_root/drivers/
cp -r bin/* $BUILD_DIR/wim_root/bin/
cp etc/config.ini $BUILD_DIR/wim_root/etc/
cp -r gui/* $BUILD_DIR/wim_root/gui/

# Create WIM file - check if wimlib is available
if command -v wimlib-imagex &> /dev/null; then
    wimlib-imagex capture $BUILD_DIR/wim_root $WIM_FILE "ndrOS" --compress=maximum
    echo "✓ WIM file created: $WIM_FILE"
else
    echo "⚠ wimlib-imagex not found. Skipping WIM creation."
    echo "  Install wimlib using: apt install wimtools"
fi

# Create ISO file if grub-mkrescue is available
if command -v grub-mkrescue &> /dev/null; then
    mkdir -p $BUILD_DIR/iso_root/boot/grub
    cp $BUILD_DIR/kernel.elf $BUILD_DIR/iso_root/boot/
    
    # Create GRUB configuration
    cat > $BUILD_DIR/iso_root/boot/grub/grub.cfg << 'EOF'
menuentry 'ndrOS 1.0.0' {
    multiboot /boot/kernel.elf
}
EOF
    
    grub-mkrescue -o $ISO_FILE $BUILD_DIR/iso_root/
    echo "✓ ISO file created: $ISO_FILE"
else
    echo "⚠ grub-mkrescue not found. Skipping ISO creation."
fi

echo ""
echo "================================"
echo "  Build Complete!"
echo "================================"
echo ""
echo "Artifacts:"
echo "  Kernel:     $BUILD_DIR/kernel.elf"
echo "  WIM Image:  $WIM_FILE"
echo "  ISO Image:  $ISO_FILE"
echo ""
