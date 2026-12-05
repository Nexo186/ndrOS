#!/usr/bin/env bash
set -euo pipefail

# Clang emits ELF directly for this target; MinGW GCC does not.
CC=${CC:-clang}
LD=${LD:-ld.lld}
TARGET_FLAGS=(--target=i686-elf)
BUILD_DIR=build

for tool in "$CC" "$LD"; do
    command -v "$tool" >/dev/null || {
        echo "Missing required tool: $tool" >&2
        echo "See QUICKSTART.md for the MSYS2 setup." >&2
        exit 1
    }
done

mkdir -p "$BUILD_DIR"
rm -rf "$BUILD_DIR/iso_root" "$BUILD_DIR"/*.o "$BUILD_DIR/kernel.elf" "$BUILD_DIR/ndros.iso.tmp"
mkdir -p "$BUILD_DIR/iso_root/boot"

CFLAGS=(-std=gnu11 -O2 -Wall -Wextra -ffreestanding -fno-builtin -fno-pic \
        -fno-pie -fno-stack-protector -fno-asynchronous-unwind-tables \
        -m32 -march=i386 -mno-sse -mno-mmx -Ikernel)

sources=(kernel/kernel.c kernel/interrupts.c kernel/pic.c \
         drivers/vbe_driver.c drivers/disk_driver.c drivers/keyboard_driver.c \
         drivers/timer_driver.c drivers/video_driver.c drivers/serial_driver.c \
         bin/shell.c gui/gui_manager.c fs/filesystem.c)
objects=()
for source in "${sources[@]}"; do
    object="$BUILD_DIR/$(basename "${source%.*}").o"
    "$CC" "${TARGET_FLAGS[@]}" "${CFLAGS[@]}" -c "$source" -o "$object"
    objects+=("$object")
done

"$CC" "${TARGET_FLAGS[@]}" "${CFLAGS[@]}" -c boot/entry.S -o "$BUILD_DIR/entry.o"
"$CC" "${TARGET_FLAGS[@]}" "${CFLAGS[@]}" -c kernel/interrupt_stubs.S -o "$BUILD_DIR/interrupt_stubs.o"
"$LD" -m elf_i386 -T boot/linker.ld --build-id=none \
    -z max-page-size=0x1000 -o "$BUILD_DIR/kernel.elf" \
    "$BUILD_DIR/entry.o" "$BUILD_DIR/interrupt_stubs.o" "${objects[@]}"

cp "$BUILD_DIR/kernel.elf" "$BUILD_DIR/iso_root/boot/kernel.elf"

SYSLINUX_DIR=tools/syslinux/bios
if command -v xorriso >/dev/null && \
   [[ -f "$SYSLINUX_DIR/core/isolinux.bin" && \
      -f "$SYSLINUX_DIR/com32/mboot/mboot.c32" && \
      -f "$SYSLINUX_DIR/com32/lib/libcom32.c32" && \
      -f "$SYSLINUX_DIR/com32/elflink/ldlinux/ldlinux.c32" ]]; then
    mkdir -p "$BUILD_DIR/iso_root/isolinux"
    cp "$SYSLINUX_DIR/core/isolinux.bin" "$BUILD_DIR/iso_root/isolinux/isolinux.bin"
    cp "$SYSLINUX_DIR/com32/mboot/mboot.c32" "$BUILD_DIR/iso_root/isolinux/"
    cp "$SYSLINUX_DIR/com32/lib/libcom32.c32" "$BUILD_DIR/iso_root/isolinux/"
    cp "$SYSLINUX_DIR/com32/elflink/ldlinux/ldlinux.c32" "$BUILD_DIR/iso_root/isolinux/"
    cat > "$BUILD_DIR/iso_root/isolinux/isolinux.cfg" <<'EOF'
DEFAULT ndros
PROMPT 0
TIMEOUT 30

LABEL ndros
    KERNEL mboot.c32
    APPEND /boot/kernel.elf
EOF
    xorriso -as mkisofs -o "$BUILD_DIR/ndros.iso.tmp" \
        -b isolinux/isolinux.bin -c isolinux/boot.cat \
        -no-emul-boot -boot-load-size 4 -boot-info-table \
        -V NDROS "$BUILD_DIR/iso_root"
    mv -f "$BUILD_DIR/ndros.iso.tmp" "$BUILD_DIR/ndros.iso"
    echo "Built $BUILD_DIR/ndros.iso"
else
    echo "ERROR: ISO build prerequisites are missing. Install MSYS2 xorriso and check tools/syslinux/bios." >&2
    exit 1
fi
