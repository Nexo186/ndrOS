# Limine bootloader files

Pinned Limine release: **v12.11.3** (https://github.com/limine-bootloader/limine).

These files are copied unmodified from the official binary release:

| File | Purpose |
|---|---|
| `limine-bios.sys` | BIOS stage 2 bootloader |
| `limine-bios-cd.bin` | BIOS El Torito CD boot image |
| `limine.exe` | Windows x86 host tool (`limine bios-install`) |

`boot/limine/limine.h` is the Limine protocol header from the same release
(`limine-protocol/include/limine.h`, 0BSD licensed).

Source archives:

- `limine-binary.zip`: SHA-256 `E441F2C36038C3F59077F3CA0C4F1C67B90044353FAD091D1EA2781F40D85CDD`
- `limine-12.11.3.tar.gz`: SHA-256 `CD64A0987CB6EE91A9F66BC0D3EBD207D08E53E5CF1C6BF9E72BCFBB0033AB97`
- `limine.h`: SHA-256 `BD2FA78D45353725952D7F9BD1FEC17E3E19E4721AF95F961D4D6B9285A1FFEB`

UEFI files (`BOOTX64.EFI`, `limine-uefi-cd.bin`) are not bundled yet; they can be
added from the same archive when the UEFI boot path is implemented.

Licensing: Limine is BSD-2-Clause (see `LICENSE`); bundled third-party notices
are in `3RDPARTY.md`.
