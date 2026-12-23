# UMIDIGI A9 Pro Kernel Source & Bring-Up

Custom kernel bring-up repository for the **UMIDIGI A9 Pro (64GB, MediaTek MT6771 / Helio P60)**.

> **Note:** UMIDIGI has not published official GPL kernel source code for the A9 Pro. This repository combines real-device extracted artifacts (`UMIDIGI_A9_Pro_64GB_V1.0_20201121`, Android 10, Linux `4.14.141`) with a ported `kernel-4.14/` source tree assembled from public GPL kernel repositories.

## Target Device Summary

| Item | Value |
| --- | --- |
| Model | UMIDIGI A9 Pro (64GB) |
| SoC / Architecture | MediaTek MT6771V/WM (`aarch64`) |
| Android Version | 10 (`QP1A.190711.020`) |
| Stock Build ID | `UMIDIGI_A9_Pro_64GB_V1.0_20201121` |
| Kernel Version | `4.14.141` (Android Clang 9.0.3 / LLVM 9.0.3svn) |
| Base DTB | `mediatek/mt6771` |
| DTBO Name | `mediatek/g2029upt_v1_gd_ym_a9pro1_q` |
| Partition Layout | Non-A/B, Dynamic Partitions (`super` 3.5 GiB) |

## Repository Structure

- `kernel-4.14/` — Ported Linux `4.14.141` kernel source tree (`a9pro_defconfig` verified with `make ARCH=arm64 a9pro_defconfig`)
  - `kernel-4.14/arch/arm64/configs/a9pro_defconfig`
  - `kernel-4.14/arch/arm64/boot/dts/mediatek/g2029upt_v1_gd_ym_a9pro1_q.dts`
- `extracted/UMIDIGI_A9_Pro_64GB_V1.0_20201121/` — Sanitized stock device artifacts:
  - `kernel/defconfig` & `kernel/config.gz`
  - `dtb/` (`dtb`, `kernel_dtb`, `recovery_dtbo`, `dtbo.img`)
  - `dts/` (`mt6771_base.dts`, `g2029upt_v1_gd_ym_a9pro1_q_dtbo.dts`)
  - `boot_header/` (`boot` and `recovery` header parameters and unpack logs)
  - `prebuilt/` (`boot_kernel`, `recovery_kernel`)
  - `vendor_modules/` (`/vendor/lib/modules/*.ko`, 8 modules)
  - `metadata/` (`device_specs.txt`, `partitions_gpt.txt`, `sha256sums.txt`)
- [docs/HARDWARE_BOM.md](docs/HARDWARE_BOM.md) — Verified hardware component & IC part number list

## Ported Source Provenance (外部公開ソースからの入手経路)

以下は外部の公開 GPL リポジトリから移植・取り込みを行ったファイル群の入手経路です（※実機から抽出・実機との一致が確認されているファイルは省略しています）。

| Ported Path (`kernel-4.14/...`) | Source Repository | Branch / Commit | Notes |
| --- | --- | --- | --- |
| `kernel-4.14/` (Base Linux `4.14.141` MT6771 tree) | https://github.com/deadman96385/android_kernel_umidigi_mt6771 | `master` @ `6bbd23c28cc5` | Base MT6771 `4.14.141` kernel tree (includes `mt6358`, `mt6370`, `rt9465`, `rt5509`, `ft8719`, `focaltech_fhd_touch`, `imx576_mipi_raw`) |
| `drivers/misc/mediatek/lcm/tekhw_lcm_mt6771/` | https://github.com/UMIDIGI-Official/UMIDIGI-BISON-Pro-Kernel | `main` @ `1dfe3d207703` | Teksun LCM framework (`CONFIG_MTK_TEKHW_LCM`, paired with real-device reconstructed `teksunhw.h` & `tekhw_a9pro_ft8719.c`) |
| `drivers/misc/mediatek/sensors-1.0/magnetometer/mmc5603/` | https://github.com/UMIDIGI-Official/UMIDIGI-BISON-Pro-Kernel | `main` @ `1dfe3d207703` | MEMSIC `MMC5603x` magnetometer (`CONFIG_MTK_MMC5603X`, proprietary `.so` excluded) |
| `drivers/misc/mediatek/sensors-1.0/alsps/stk3332_auto/` | https://github.com/UMIDIGI-Official/UMIDIGI-BISON-Pro-Kernel | `main` @ `1dfe3d207703` | Sensortek `STK3332` / `STK333x` ALS/PS driver |
| `drivers/misc/mediatek/imgsensor/src/mt6771/ov16885_mipi_raw/` | https://github.com/UMIDIGI-Official/UMIDIGI-BISON-Pro-Kernel | `main` @ `1dfe3d207703` | OmniVision `OV16885` 16MP rear ultrawide camera sensor |
| `drivers/misc/mediatek/imgsensor/src/mt6771/gc2375h_mipi_raw/` | https://github.com/UMIDIGI-Official/UMIDIGI-BISON-Pro-Kernel | `main` @ `1dfe3d207703` | GalaxyCore `GC2375H` 2MP rear auxiliary camera sensor |
| `drivers/misc/mediatek/sensors-1.0/accelerometer/mir3da/` | https://github.com/nasreirma/android_kernel_common_MT6763 | `master` @ `c23ab5be55b5` | MiraMEMS `mir3da` accelerometer (`mediatek,gsensor_mir3da` / `mediatek,mir3da` DT compatibles added, `CONFIG_SENSORS_MIR3DA`) |
| `drivers/misc/mediatek/imgsensor/src/common/v1_1/imx616_mipi_raw/` | https://github.com/HelloVolla/android_kernel_volla_mt6789 | `volla-12.1` @ `0b0e1435e568` | Sony `IMX616` 32MP rear main camera sensor (adapted Makefile & MTK 4.14 `feature_control`) |
| `drivers/misc/mediatek/imgsensor/src/common/v1_1/ov02b_mipi_raw/` | https://github.com/Jayedkhan800/ice-kernel | `main` @ `8f98ee2aa9be` | OmniVision `OV02B` 2MP rear auxiliary camera sensor |
| `sound/soc/codecs/aw87339/` | https://github.com/realme-kernel-opensource/realme5-kernel-source | `master` @ `9f3bb6686925` | Awinic `AW87339` SmartPA (`awinic,aw87339_pa` DT compatible added, `CONFIG_SND_SOC_AW87339`) |
| `drivers/input/fingerprint/sunwave_fp_tee/` | https://github.com/realme-kernel-opensource/realmeC11_realmeC12_realmeC15_AndroidQ-kernel-source | `master` @ `75ba56978e5c` | Sunwave SPI TEE fingerprint driver (`CONFIG_MTK_FINGERPRINT_SUNWAVECORP`) |
| `drivers/misc/mediatek/sensors-1.0/temperature/fm78100/` | https://github.com/techyminati/android_kernel_gigaset_mt6768 | `android-12.0` @ `4fcf681f1778` | Fudan Micro `FM78100` IR thermometer (`mediatek,temp_fm78100` DT compatible added, `earlysuspend.h` guarded, `CONFIG_MTK_TEMP_FM78100`) |

### Remaining Bring-Up Items (今後の課題)

- Full `Image.gz-dtb` + `dtbo.img` link verification and real-device boot testing
- Wi-Fi / BT / GPS / FM `.ko` modules (`wlan_drv_gen3.ko`, `wmt_drv.ko`, etc. — reuse stock `4.14.141` prebuilt `.ko` with matching ABI / `MODVERSIONS`, or port external MediaTek connectivity sources)

> **Windows / WSL Note:** Because `kernel-4.14/` is a standard Linux kernel tree containing case-sensitive header pairs (e.g. `include/uapi/linux/netfilter/xt_CONNMARK.h` and `xt_connmark.h`), check out and build this repository on a **case-sensitive Linux filesystem** (such as WSL2 ext4).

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
