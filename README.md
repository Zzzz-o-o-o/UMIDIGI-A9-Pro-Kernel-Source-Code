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
- `boot_header/` — Boot and recovery image header parameters (`HEADER_VER=2`, `PAGESIZE=2048`, cmdline, OS patch level)
- `prebuilt/` — Unpacked prebuilt stock Linux `4.14.141` kernel binaries (`boot_kernel`, `recovery_kernel`)
- `vendor_modules/` — Stock `/vendor/lib/modules/*.ko` kernel modules (`wlan_drv_gen3.ko`, `wmt_drv.ko`, `wmt_chrdev_wifi.ko`, `bt_drv.ko`, `gps_drv.ko`, `fmradio_drv.ko`, `fpsgo.ko`, `met.ko`)
- `metadata/` — Sanitized `device_specs.txt`, `partitions_gpt.txt`, and `sha256sums.txt`

## Excluded Files

The following are intentionally excluded via `.gitignore`:

- Full raw firmware dumps (`stock_rom/`, including `super.img` 3.5 GiB)
- Device-unique / personal data (serial numbers, IMEIs, SIM/carrier properties, runtime `/sys/firmware/fdt`, `userdata`, `nvram`/`nvdata`, etc.)
- Local host tools (`tools/`)
