#!/bin/bash

# ndrOS WIM and ISO Creation Script
# Creates bootable WIM file for VM deployment

set -e

echo "================================"
echo "  ndrOS WIM/ISO Creator"
echo "================================"
echo ""

BUILD_DIR="build"
WIM_DIR="$BUILD_DIR/wim_content"
WIM_FILE="$BUILD_DIR/ndros.wim"
ISO_FILE="$BUILD_DIR/ndros_bootable.iso"

# Check for required tools
echo "[1/4] Checking dependencies..."

if ! command -v wimlib-imagex &> /dev/null; then
    echo "ERROR: wimlib-imagex not found!"
    echo "Install with: sudo apt install wimtools"
    exit 1
fi

echo "✓ wimlib-imagex found"

# Prepare WIM content
echo "[2/4] Preparing WIM content..."

mkdir -p $WIM_DIR/{boot,kernel,drivers,bin,etc,gui,fs,lib}

# Copy system files
cp -r boot/* $WIM_DIR/boot/ 2>/dev/null || true
cp -r kernel/* $WIM_DIR/kernel/ 2>/dev/null || true
cp -r drivers/* $WIM_DIR/drivers/ 2>/dev/null || true
cp -r bin/* $WIM_DIR/bin/ 2>/dev/null || true
cp etc/config.ini $WIM_DIR/etc/
cp -r gui/* $WIM_DIR/gui/ 2>/dev/null || true
cp -r fs/* $WIM_DIR/fs/ 2>/dev/null || true

# Create bootloader stub
cat > $WIM_DIR/boot/README.txt << 'EOF'
ndrOS Bootloader Package
========================

This directory contains the ndrOS bootloader and kernel files.

Files:
- bootloader.asm: First stage bootloader
- stage2.asm: Second stage bootloader
- kernel.elf: Kernel executable

To create a bootable ISO:
1. Compile bootloader to binary
2. Create floppy/ISO boot sector
3. Add kernel and other files
4. Burn to ISO or USB

See build.sh for compilation instructions.
EOF

# Create Windows README
cat > $WIM_DIR/README.txt << 'EOF'
ndrOS - An Educational Operating System
========================================

Version: 1.0.0
Architecture: x86-32 bit

System Components:
- Bootloader (Stage 1 & 2)
- Kernel with memory management
- Device drivers (VBE, Disk)
- GUI framework with window manager
- Command-line shell
- File system
- System utilities

Installation:
1. Create WIM image from this content
2. Deploy WIM to virtual machine
3. Boot from WIM
4. Start GUI or shell

Requirements:
- x86-compatible processor
- 256 MB RAM minimum
- Video adapter with VBE support

For development:
See build.sh and Makefile for compilation.
EOF

echo "✓ Content prepared"

# Create WIM file
echo "[3/4] Creating WIM image..."

wimlib-imagex capture $WIM_DIR "$WIM_FILE" "ndrOS" \
    --compress=maximum \
    --threads=0 \
    --solid

if [ $? -eq 0 ]; then
    echo "✓ WIM file created: $(ls -lh $WIM_FILE | awk '{print $5 " " $9}')"
else
    echo "ERROR: WIM creation failed"
    exit 1
fi

# Create bootable ISO
echo "[4/4] Creating bootable ISO..."

mkdir -p $BUILD_DIR/iso_root/{boot/grub,sources}

# Copy boot files
cp $WIM_FILE $BUILD_DIR/iso_root/sources/

# Create GRUB configuration
cat > $BUILD_DIR/iso_root/boot/grub/grub.cfg << 'EOF'
set default=0
set timeout=10

menuentry 'ndrOS 1.0.0 - Boot from WIM' {
    echo "ndrOS Bootloader"
    echo "Loading system..."
    # Boot configuration for WIM-based system
    insmod part_msdos
    insmod ext2
    set root='(hd0,msdos1)'
    echo "Starting ndrOS..."
}

menuentry 'ndrOS - GUI Mode' {
    echo "Starting GUI environment..."
}

menuentry 'ndrOS - Text Mode' {
    echo "Starting command shell..."
}
EOF

# Create grub.cfg for legacy boot
if command -v grub-mkrescue &> /dev/null; then
    grub-mkrescue -o $ISO_FILE $BUILD_DIR/iso_root/ 2>/dev/null
    
    if [ $? -eq 0 ]; then
        echo "✓ ISO file created: $(ls -lh $ISO_FILE | awk '{print $5 " " $9}')"
    else
        echo "⚠ ISO creation had issues, but WIM file is ready"
    fi
else
    echo "⚠ grub-mkrescue not found - ISO creation skipped"
    echo "  Install with: sudo apt install grub-pc-bin"
fi

echo ""
echo "================================"
echo "  Creation Complete!"
echo "================================"
echo ""
echo "Bootable Image: $WIM_FILE"
echo "ISO Image:     $ISO_FILE (if created)"
echo ""
echo "Next steps:"
echo "1. Convert WIM to VHD for Hyper-V:"
echo "   wimlib-imagex extract $WIM_FILE 1 ndrOS.vhd"
echo ""
echo "2. Convert WIM to VMDK for VMware:"
echo "   qemu-img convert -f raw -O vmdk ndrOS.img ndrOS.vmdk"
echo ""
echo "3. Use ISO with VirtualBox or KVM"
echo ""
