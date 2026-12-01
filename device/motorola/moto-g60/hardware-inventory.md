# Hardware inventory and audit questions

This is a research checklist, not a completed physical inventory. “Unknown” means this repository has no target-specific primary evidence.

| Subsystem | What is established | Required XT2135-2 evidence |
|---|---|---|
| Application processor | Snapdragon 732G / SM7150-AC family | CPU MIDR/feature registers, boot log, exact board revision |
| Memory | Not confirmed | DTB memory/reserved-memory nodes; actual RAM configuration |
| Storage | Not confirmed | UFS/eMMC identification, controller/PHY, partition table, boot image metadata |
| Display | Not identified | Panel/bridge/controller, DSI lanes/timing, backlight, boot framebuffer details |
| Touch | Not identified | Controller part, I2C/SPI address, IRQ, reset and firmware requirements |
| Graphics | Adreno 618 family | GPU revision, GMU/firmware, IOMMU, memory heaps, source driver versions |
| Wi-Fi/Bluetooth | Motorola declaration lists WLAN/BT 5.0 | Chip/module, transport, calibration files, firmware dependencies |
| Audio | Platform capability only | Codec/DSP/amplifier IDs, routing, firmware and clocks |
| Cameras | SoC has ISP capabilities | Exact sensor/actuator/EEPROM set, ISP path and calibration dependencies |
| USB | Product uses USB-C (verify exact hardware/configuration) | Controller, PHY, USB role, fastboot/EDL/serial availability |
| Cellular | Motorola declaration lists supported radio categories/bands | Modem/antenna/RF components, firmware, SIM interfaces and regulatory configuration |
| Sensors/NFC/GNSS | Motorola lists GNSS and NFC; precise modules unknown | Sensor hub/bus/IRQ, NFC/GNSS parts, calibration and firmware |
| Security | Qualcomm platform advertises secure-boot/TEE functions | Actual AVB state, bootloader lock/unlock status, rollback and secure-world configuration |

## Capture procedure proposal (read-only)

On an authorized lab unit, identify the SKU and software channel; record Android build fingerprint and boot state; capture `/sys/firmware/fdt` or equivalent DTB, boot log, partition metadata, and relevant sysfs hardware IDs; hash each capture and preserve locally outside Git if it contains vendor data. Correlate with the matching Motorola kernel/device-tree release. Never infer an exact bill of materials from a generic Moto G60 listing.

## References

- [Motorola declaration](https://en-us.support.motorola.com/ci/fattach/get/79315385/1664922506/redirect/1/filename/XT2135-2_Moto%2BG60%2BVision%2BMC38C%2BRED%2BDoC.pdf)
- [Qualcomm Snapdragon 732G platform details](https://www.qualcomm.com/smartphones/products/7-series/snapdragon-732g-mobile-platform)
- [Android device tree / boot image documentation](https://source.android.com/docs/core/architecture/bootloader/dtb-images)
- [Motorola device tree community source (hanoip; not OEM certification)](https://github.com/motorola-sm6150-devs/device_motorola_hanoip)

## User-provided ADB audit observations

The owner supplied direct ADB results reporting `ro.boot.hardware=qcom`, board platform `sm6150`, SoC model `SM7150`, and SoC manufacturer `QTI`; the device and vendor-device codename were `hanoip`. The capture was not independently re-run by this project. These strings do not identify the exact board revision, component part numbers, bus addresses, IRQs, memory map, or drivers. Preserve the difference between board platform `sm6150`, reported SoC model `SM7150`, and the existing product-specification claim `SM7150-AC`; their relationship remains unresolved.

The reported boot device `1d84000.ufshc` is an Android boot-device identifier only; no storage part, partition map, sizes, or image content was collected in the supplied results. The `/proc/cpuinfo` attempt failed due to shell syntax and contributes no CPU-feature evidence.

