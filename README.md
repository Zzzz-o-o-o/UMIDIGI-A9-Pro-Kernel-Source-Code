# UMIDIGI A9 Pro Kernel Bring-Up & Extracted Artifacts

Custom kernel exploration repository for the **UMIDIGI A9 Pro (64GB, MediaTek MT6771 / Helio P60)**.

> **Note:** UMIDIGI has not published official GPL kernel source code for the A9 Pro. This repository currently contains **sanitized stock kernel artifacts extracted from a real device** (`UMIDIGI_A9_Pro_64GB_V1.0_20201121`, Android 10, Linux `4.14.141`) to serve as the reference base for MT6771 4.14.141 custom kernel bring-up.

## Target Device Summary

| Item | Value |
| --- | --- |
| Model | UMIDIGI A9 Pro (64GB) |
| SoC / Architecture | MediaTek MT6771 (`aarch64`) |
| Android Version | 10 (`QP1A.190711.020`) |
| Stock Build ID | `UMIDIGI_A9_Pro_64GB_V1.0_20201121` |
| Kernel Version | `4.14.141` (Android Clang 9.0.3 / LLVM 9.0.3svn) |
| Base DTB | `mediatek/mt6771` |
| DTBO Name | `mediatek/g2029upt_v1_gd_ym_a9pro1_q` |
| Partition Layout | Non-A/B, Dynamic Partitions (`super` 3.5 GiB) |

## Repository Contents

Under `extracted/UMIDIGI_A9_Pro_64GB_V1.0_20201121/`:

- `kernel/defconfig` & `kernel/config.gz` — Exact running kernel configuration extracted from `/proc/config.gz`
- `dtb/` — Device Tree Blobs (`dtb`, `kernel_dtb`, `recovery_dtbo`, `dtbo.img`) extracted from firmware partitions
- `dts/` — Decompiled Device Tree Sources (`mt6771_base.dts`, `g2029upt_v1_gd_ym_a9pro1_q_dtbo.dts`, decompiled with `DTC 1.7.0`)
- `boot_header/` — Boot and recovery image header parameters (`HEADER_VER=2`, `PAGESIZE=2048`, cmdline, OS patch level)
- `prebuilt/` — Unpacked prebuilt stock Linux `4.14.141` kernel binaries (`boot_kernel`, `recovery_kernel`)
- `vendor_modules/` — Stock `/vendor/lib/modules/*.ko` kernel modules (`wlan_drv_gen3.ko`, `wmt_drv.ko`, `wmt_chrdev_wifi.ko`, `bt_drv.ko`, `gps_drv.ko`, `fmradio_drv.ko`, `fpsgo.ko`, `met.ko`)
- `metadata/` — Sanitized `device_specs.txt`, `partitions_gpt.txt`, and `sha256sums.txt`

Documentation:

- [docs/HARDWARE_BOM.md](docs/HARDWARE_BOM.md) — Verified hardware component & IC part number list (SoC, SK hynix uMCP, FocalTech FT8719 TDDI, 5 cameras, PMICs, SmartPA, sensors, wireless combo)

## Large Stock Firmware Images (Hugging Face)

Firmware images exceeding GitHub's 100 MB file limit (such as `super.img` and `md1img.img`) together with the sanitized stock partition dumps (24 images total, excluding Magisk-patched `boot.img`) are hosted on Hugging Face:

- **Hugging Face Dataset**: https://huggingface.co/datasets/Zzzzooo/UMIDIGI-A9-Pro-Kernel-Source-Code
- **All Stock Images (`images/`)**: https://huggingface.co/datasets/Zzzzooo/UMIDIGI-A9-Pro-Kernel-Source-Code/tree/main/UMIDIGI_A9_Pro_64GB_V1.0_20201121/images
- **Checksums (`SHA256SUMS.txt`)**: https://huggingface.co/datasets/Zzzzooo/UMIDIGI-A9-Pro-Kernel-Source-Code/blob/main/SHA256SUMS.txt

Key large files (>100 MB):

| File | Size | Direct Link |
| --- | ---: | --- |
| `super.img` | 3,584.00 MiB | [Download from Hugging Face](https://huggingface.co/datasets/Zzzzooo/UMIDIGI-A9-Pro-Kernel-Source-Code/resolve/main/UMIDIGI_A9_Pro_64GB_V1.0_20201121/images/super.img) |
| `md1img.img` | 100.00 MiB | [Download from Hugging Face](https://huggingface.co/datasets/Zzzzooo/UMIDIGI-A9-Pro-Kernel-Source-Code/resolve/main/UMIDIGI_A9_Pro_64GB_V1.0_20201121/images/md1img.img) |

## Excluded Files

The following are intentionally excluded from both GitHub and Hugging Face:

- Magisk-patched `boot.img` (unpacked stock kernel binary and boot headers are included under `extracted/`)
- Device-unique / personal data (serial numbers, IMEIs, SIM/carrier properties, runtime `/sys/firmware/fdt`, `userdata`, `nvram`/`nvdata`, `protect1`/`protect2`, `persist`, `proinfo`, `seccfg`, etc.)
- Local host tools (`tools/`) and raw local dump directory (`stock_rom/` via `.gitignore`)

## License

This repository is licensed under the **GNU General Public License v2.0 (GPL-2.0)** — see [LICENSE](LICENSE) (following [UMIDIGI-Official/UMIDIGI-F2-Kernel-Source-Code](https://github.com/UMIDIGI-Official/UMIDIGI-F2-Kernel-Source-Code)).
