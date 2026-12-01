# Hardware compatibility research

Compatibility is a property of a specific driver, firmware, interface, and device revision, not a general property of ARM64. The device-level matrix lives in [architecture/COMPATIBILITY-MATRIX.md](../architecture/COMPATIBILITY-MATRIX.md); detailed target facts and unresolved variant questions live in [device/motorola/moto-g60/](../device/motorola/moto-g60/README.md).

## Known platform facts

Qualcomm identifies Snapdragon 732G as part SM7150-AC, with a 64-bit Kryo 470 CPU up to 2.3 GHz and Adreno 618 GPU. Qualcomm's product brief describes platform-level capabilities. Those capabilities do not prove that every feature, radio, memory configuration, GPU mode, or board implementation is present/enabled in XT2135-2.

Motorola's declaration confirms that XT2135-2 includes WLAN, Bluetooth, GPS-family reception, and NFC, and lists radio bands. It does not identify the exact module, bus topology, firmware revision, touch controller, display bridge, audio codec, camera sensors, sensor hub, or memory/storage part numbers.

## Driver work implied

Each subsystem needs (1) the exact hardware instance and bus/register description, (2) power/clock/reset/IOMMU/interrupt integration, (3) any required firmware and its legal availability, (4) a Darwin/XNU driver or compatibility layer, and (5) reproducible function and stability tests. Linux/Android drivers are useful evidence about interfaces and sequencing but are not drop-in IOKit drivers.

## Research order

Start with low-risk observability: stock device tree, boot logs, sysfs, kernel source matching the shipping build, board schematics or official documentation if public. Then group peripherals by shared power/firmware dependencies. Defer modem, camera, secure storage, and GPU acceleration until basic boot and memory/interrupt handling are proven.

## References

- [Qualcomm Snapdragon 732G](https://www.qualcomm.com/smartphones/products/7-series/snapdragon-732g-mobile-platform)
- [Qualcomm Snapdragon 732G product brief (PDF)](https://www.qualcomm.com/content/dam/qcomm-martech/dm-assets/documents/qualcomm-snapdragon-732g-mobile-platform-product-brief.pdf)
- [Motorola XT2135-2 Declaration of Conformity](https://en-us.support.motorola.com/ci/fattach/get/79315385/1664922506/redirect/1/filename/XT2135-2_Moto%2BG60%2BVision%2BMC38C%2BRED%2BDoC.pdf)
- [Motorola kernel-msm source](https://github.com/MotorolaMobilityLLC/kernel-msm)
- [AOSP device tree/boot documentation](https://source.android.com/docs/core/architecture/bootloader/dtb-images)

## User-provided ADB evidence and limits

The owner supplied ADB observations of hardware `qcom`, board platform `sm6150`, SoC model `SM7150`, and SoC manufacturer `QTI`. The values are recorded as device reports, not as verified chip identities or board-level specifications. The existing Qualcomm specification claim identifies Snapdragon 732G / `SM7150-AC`; the reported `sm6150` and `SM7150` strings do not match one another or fully reconcile with that claim. The discrepancy remains open and unexplained. No specific module, register map, interrupt, driver, or physical hardware function can be inferred from these strings alone.

