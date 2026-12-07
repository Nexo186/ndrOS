#!/usr/bin/env bash
set -euo pipefail

# Build the x86-64 kernel and a BIOS-bootable Limine ISO.
# Requires MSYS2 UCRT64 with Clang, LLD, and xorriso, plus the pinned
# bootloader files under tools/limine. This project targets Windows/MSYS2, so
# the bundled Windows limine.exe is used to install the BIOS stages.

CC=${CC:-clang}
LD=${LD:-ld.lld}
TARGET_FLAGS=(--target=x86_64-elf)
BUILD_DIR=build64

for tool in "$CC" "$LD"; do
    command -v "$tool" >/dev/null || {
        echo "Missing required tool: $tool" >&2
        echo "See QUICKSTART.md for the MSYS2 setup." >&2
        exit 1
    }
done

mkdir -p "$BUILD_DIR"
rm -rf "$BUILD_DIR/iso_root" "$BUILD_DIR"/*.o "$BUILD_DIR/kernel.elf" \
       "$BUILD_DIR/ndros64.iso.tmp" "$BUILD_DIR/ndros64-nofb.iso.tmp"
mkdir -p "$BUILD_DIR/iso_root/boot/limine"

CFLAGS=(-std=gnu11 -O2 -Wall -Wextra -ffreestanding -fno-builtin \
        -fno-stack-protector -fno-stack-check -fno-lto -fno-PIC -fno-pie \
        -mno-red-zone -mcmodel=kernel -mno-sse -mno-mmx -mno-80387 \
        -Iboot/limine -Iarch/x86_64)

ISO_NAME=ndros64.iso
if [ "${NDROS_TEST_NO_FRAMEBUFFER:-0}" = "1" ]; then
    CFLAGS+=(-DNDROS_TEST_NO_FRAMEBUFFER)
    ISO_NAME=ndros64-nofb.iso
fi

sources=(arch/x86_64/kernel.c arch/x86_64/serial.c arch/x86_64/fb.c \
         arch/x86_64/font8x16.c arch/x86_64/boot_info.c \
         arch/x86_64/interrupts.c arch/x86_64/pic.c arch/x86_64/pit.c \
         arch/x86_64/keyboard.c arch/x86_64/filesystem.c arch/x86_64/shell.c)
objects=()
for source in "${sources[@]}"; do
    object="$BUILD_DIR/$(basename "${source%.*}").o"
    "$CC" "${TARGET_FLAGS[@]}" "${CFLAGS[@]}" -c "$source" -o "$object"
    objects+=("$object")
done

"$CC" "${TARGET_FLAGS[@]}" "${CFLAGS[@]}" -c boot/limine/entry.S -o "$BUILD_DIR/entry.o"
"$CC" "${TARGET_FLAGS[@]}" "${CFLAGS[@]}" -c arch/x86_64/interrupt_stubs.S -o "$BUILD_DIR/interrupt_stubs.o"
"$LD" -m elf_x86_64 -T boot/limine/linker.ld --build-id=none \
    -z max-page-size=0x1000 -o "$BUILD_DIR/kernel.elf" \
    "$BUILD_DIR/entry.o" "$BUILD_DIR/interrupt_stubs.o" "${objects[@]}"

cp "$BUILD_DIR/kernel.elf" "$BUILD_DIR/iso_root/boot/kernel.elf"
cp tools/limine/limine-bios.sys tools/limine/limine-bios-cd.bin "$BUILD_DIR/iso_root/boot/limine/"
cp boot/limine/limine.conf "$BUILD_DIR/iso_root/boot/limine/limine.conf"

xorriso -as mkisofs -R -r -J \
    -partition_offset 64 \
    -b boot/limine/limine-bios-cd.bin -no-emul-boot -boot-load-size 4 \
    -boot-info-table --protective-msdos-label \
    -V NDROS64 "$BUILD_DIR/iso_root" -o "$BUILD_DIR/$ISO_NAME.tmp"

tools/limine/limine.exe bios-install "$BUILD_DIR/$ISO_NAME.tmp"
mv -f "$BUILD_DIR/$ISO_NAME.tmp" "$BUILD_DIR/$ISO_NAME"
echo "Built $BUILD_DIR/$ISO_NAME"
