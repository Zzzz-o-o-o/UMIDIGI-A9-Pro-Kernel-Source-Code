# UMIDIGI A9 Pro (64GB) Hardware Component List (BOM)

実機（`UMIDIGI_A9_Pro_64GB_V1.0_20201121` / Android 10 / Linux `4.14.141`）の `sysfs`・`/proc/driver/camera_info`・`dmesg`・`/vendor/firmware/`・`/proc/config.gz` および逆コンパイル済み Device Tree（`mt6771_base.dts`, `g2029upt_v1_gd_ym_a9pro1_q_dtbo.dts`）から特定した採用部品・IC の型番一覧です。

---

## 1. コア・メモリ・ストレージ

| カテゴリ | メーカー | 型番 / モデル | 接続・仕様 | 確認根拠 |
| --- | --- | --- | --- | --- |
| **SoC / CPU** | MediaTek | **MT6771V/WM** (Helio P60) | Octa-core: 4x Cortex-A73 (`0xd09`) + 4x Cortex-A53 (`0xd03`), `aarch64` | `/proc/cpuinfo`, `mt6771_base.dts` |
| **GPU** | ARM | **Mali-G72 MP3** | 3 cores `r0p3` (`0x6221`), Bifrost, Driver `r20p0` | `/sys/devices/platform/*.mali/gpuinfo`, `dumpsys SurfaceFlinger` |
| **RAM + ストレージ (uMCP)** | SK hynix | **H9HQ53AECMMDAR** (rev `0003`) | 64GB UFS 2.1 (`59.6 GiB`) + 4GB LPDDR4X (`MemTotal: 3,835,860 kB`) 統合 uMCP | `/sys/block/sd{a,b,c}/device/{vendor,model,rev}`, `/proc/meminfo` |

---

## 2. 電源管理 (PMIC)・充電・USB

| カテゴリ | メーカー | 型番 / モデル | 接続・仕様 | 確認根拠 |
| --- | --- | --- | --- | --- |
| **メイン PMIC** | MediaTek | **MT6358** | レギュレータ・RTC・AUXADC・バッテリーゲージ (`mt6358_gauge`)・内蔵オーディオコーデック (`mt_soc_codec_63xx`) | `mt6771_base.dts`, `defconfig` (`CONFIG_MTK_PMIC_CHIP_MT6358=y`) |
| **サブ PMIC / 充電器 / PD** | MediaTek | **MT6370** | I2C `5-0034` (`mt6370_pmu`), 充電 (`mt6370_pmu_charger`), バックライト (`mt6370_pmu_bled`), フラッシュ LED (`fled1/2`), DSV/LDO, USB Type-C PD (`5-004e`, `TCPC_MT6370`) | `/sys/bus/i2c/devices/5-0034`, `dmesg`, DTBO |
| **スレーブ充電器（DT 定義）** | Richtek | **RT9465** | I2C `6-004b` (`richtek,rt9465`) ※DTBO に定義あり（実機上はドライバ未バインド） | `g2029upt_v1_gd_ym_a9pro1_q_dtbo.dts` |
| **バッテリー** | — | Li-ion（公称 4150 mAh クラス） | 充電管理: MT6370 / ゲージ: MT6358 | `/sys/class/power_supply/battery` |

---

## 3. ディスプレイ・タッチパネル

| カテゴリ | メーカー | 型番 / モデル | 接続・仕様 | 確認根拠 |
| --- | --- | --- | --- | --- |
| **ディスプレイ / タッチ TDDI IC** | FocalTech | **FT8719** (`IC ID: 0x8719`) | FHD+ `1080x2340` 統合 TDDI。LCM: `ft8719_fhdplus2340_dsi_vdo_wcl`（`teksun_lcm` 経由）、Touch: `fts_ts` (`cap_touch_ft` @ I2C `0-0038`, IRQ 19, 最大 5 点タッチ) | `dmesg`, `/sys/bus/i2c/devices/0-0038/fts_driver_info` |
| **バックライトドライバ** | MediaTek | **MT6370 BLED** | `mt6370_pmu_bled`（MT6370 内蔵） | `/sys/class/leds/mt6370_pmu_bled` |

---

## 4. カメラモジュール（全 5 眼）

実機 `/proc/driver/camera_info` および `dumpsys media.camera` でプローブされた全 5 センサー：

| ID | 配置 | メーカー | 型番 | 解像度 / 仕様 | ドライバ名 |
| --- | --- | --- | --- | --- | --- |
| `CAM[0]` | **リア・メイン** | Sony | **IMX616** | `6560x4928` (32MP), 4-lane MIPI, MCLK 24MHz, PDAF VC | `imx616_mipi_raw` |
| `CAM[1]` | **フロント** | Sony | **IMX576** | `5760x4312` (24MP / binning `2800x2096`), 4-lane MIPI, HDR | `imx576_mipi_raw` |
| `CAM[2]` | **リア・補助 (深度/マクロ)** | GalaxyCore | **GC2375H** | `1600x1200` (2MP), 1-lane MIPI | `gc2375h_mipi_raw` |
| `CAM[3]` | **リア・超広角** | OmniVision | **OV16885** | `4608x3456` / `4704x3536` (16MP), 4-lane MIPI | `ov16885_mipi_raw` |
| `CAM[4]` | **リア・補助 (マクロ/深度)** | OmniVision | **OV02B** (`OV02B10`/`OV02B1B`) | `1600x1200` (2MP), 1-lane MIPI | `ov02b_mipi_raw` |

* **カメラ制御バス (I2C)**: Main (`2-001a`, EEPROM `2-0050`, AF `2-0072`), Sub (`4-0035`, EEPROM `4-0054`, Main2 AF `4-0072`), Main2 (`6-0010`, EEPROM `6-0051`)
* **カメラ EEPROM 候補 (`defconfig`)**: ROHM `BRCB032GWZ_3`, Giantec `GT24C32A`, ON Semi `CAT24C16` (`CONFIG_CUSTOM_KERNEL_CAM_CAL_DRV`)

---

## 5. オーディオ

| カテゴリ | メーカー | 型番 / モデル | 接続・仕様 | 確認根拠 |
| --- | --- | --- | --- | --- |
| **スピーカーアンプ (SmartPA)** | Awinic | **AW87339** | I2C `3-0058` (`awinic,aw87339_pa`), ドライバ `aw87339_pa`, パラメータ `/vendor/firmware/aw87339_*.bin` | `/sys/bus/i2c/devices/3-0058`, DTBO, `defconfig` |
| **内蔵オーディオコーデック** | MediaTek | **MT6358 内蔵コーデック** | `mt-snd-card` / `mt-soc-codec` (`mt_soc_codec_63xx`) | `/proc/asound/cards`, `mt6771_base.dts` |
| **オーディオアンプ（カーネル候補）** | Richtek | **RT5509** | `CONFIG_SND_SOC_RT5509=y`（※実機 I2C にバインドされているのは AW87339） | `defconfig` |

---

## 6. センサー・生体認証

| カテゴリ | メーカー | 型番 / モデル | 接続・仕様 | 確認根拠 |
| --- | --- | --- | --- | --- |
| **赤外線体温計（A9 Pro 固有）** | Fudan Micro (復旦微電子) | **FM78100** | I2C `1-0044` (`mediatek,temp_fm78100`), ドライバ `fm78100` | `/sys/bus/i2c/devices/1-0044`, DTBO, `defconfig` (`CONFIG_MTK_TEMP_FM78100=y`) |
| **指紋センサー** | Sunwave | **SW9xxx 系 (`sunwave330_tee71`)** | SPI `spi0.0` (`mediatek,finger-spi`), ドライバ `sunwave-fp` | `/sys/bus/spi/drivers/sunwave-fp`, `odm.teksun.fingerprint.chip`, DTBO |
| **加速度センサー (G-sensor)** | MiraMEMS | **DA2xx / DA3xx 系 (`mir3da`)** | I2C `1-0026` (`mediatek,gsensor_mir3da`), ドライバ `mir3da` | `/sys/bus/i2c/devices/1-0026`, DTBO |
| **磁気センサー (電子コンパス)** | MEMSIC | **MMC5603x** | I2C `1-0030` (`mediatek,mag_mmc5603x`), ドライバ `mmc5603x` | `/sys/bus/i2c/devices/1-0030`, DTBO |
| **近接・照度センサー (ALS/PS)** | Sensortek | **STK3332 / STK333x** | I2C `1-0047` (`mediatek,alsps_stk3332_auto`), ドライバ `stk333x` | `/sys/bus/i2c/devices/1-0047`, DTBO |

*(※DTBO にはマルチベンダー対応のフォールバック定義として `mxc6655`, `bmi160`, `ltr559`, `stk3x1x`, `stk3x3x`, `bmp280`, `cap_touch_ilitek` 等も含まれていますが、上記が実機で実際にバインド・稼働している部品です。)*

---

## 7. 通信・無線 (Wi-Fi / Bluetooth / GPS / FM / LTE)

| カテゴリ | メーカー | 型番 / モデル | 接続・仕様 | 確認根拠 |
| --- | --- | --- | --- | --- |
| **ワイヤレスコンボ (RF チップ)** | MediaTek | **MT6631** + **CONSYS_6771** | Wi-Fi / BT / GPS / FM 統合コンボ。`.ko`: `wlan_drv_gen3.ko`, `wmt_drv.ko`, `wmt_chrdev_wifi.ko`, `bt_drv.ko`, `gps_drv.ko`, `fmradio_drv.ko` | `defconfig` (`CONSYS_6771`), `/vendor/firmware/mt6631_fm_v1_*.bin`, `WIFI_RAM_CODE_6759`, `lsmod` |
| **セルラーモデム** | MediaTek | **MT6771 内蔵 LTE モデム** | Baseband `MOLY.LR12A.R3.MP.V96.9`, Dual SIM (`MD1_SUPPORT=10`) | `getprop gsm.version.baseband`, `defconfig` |
| **NFC** | — | **非搭載（無効）** | `CONFIG_NFC_CHIP_SUPPORT` 未設定（DTBO に空ノード定義のみ） | `defconfig` |

---

## 8. プラットフォーム / ODM 識別情報

* **ODM フレームワーク**: Teksun (`tekhw` / `teksun_lcm` / `teksunhw` パーティション)
* **ボードコード**: `g2029upt_v1_gd_ym_a9pro1_q`
* **TEE (Trusted Execution Environment)**: Microtrust (`microtrust,utos`, `odm.teksun.support.tee=true`)
