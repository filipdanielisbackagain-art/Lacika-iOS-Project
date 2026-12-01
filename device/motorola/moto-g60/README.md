# Motorola moto g60 vision (XT2135-2)

**Codename:** `hanoip` (seen in community/device-tree sources)

**SoC:** Qualcomm Snapdragon 732G, part SM7150-AC (Qualcomm platform specification)

**Project status:** no Lacika kernel, image, or driver has been built or tested on this device.

This directory concerns the exact XT2135-2 variant, often marketed as moto g60 vision. Do not silently merge XT2135-1, Moto G40 Fusion XT2147-1, or other `hanoip` sibling-device facts. Motorola identifies XT2135-2 in its own declaration; community Android device sources identify the shared `hanoip` family. Exact unit and software channel still need to be read from the target device.

## Evidence snapshot

- **Documented by Motorola:** model name/code and radio certification capabilities in [XT2135-2 Declaration of Conformity](https://en-us.support.motorola.com/ci/fattach/get/79315385/1664922506/redirect/1/filename/XT2135-2_Moto%2BG60%2BVision%2BMC38C%2BRED%2BDoC.pdf).
- **Documented by Qualcomm:** 64-bit Kryo 470 CPU up to 2.3 GHz and Adreno 618 as Snapdragon 732G platform features. See [Qualcomm](https://www.qualcomm.com/smartphones/products/7-series/snapdragon-732g-mobile-platform).
- **Android release correction:** the Moto G60 launched with Android 11; Motorola's Android 12 user guide and update documentation describe Android 12 as an upgrade. Do not label Android 12 the original factory OS without evidence for a specific unit.
- **Unverified on the project target:** bootloader unlock/temporary boot capability, partition layout, DTB contents, current build fingerprint, exact panel/touch/GPU/radio/storage parts, and peripheral-driver feasibility.

## Documents

- [Device specifications and source confidence](device-specifications.md)
- [Hardware inventory and audit questions](hardware-inventory.md)
- [Compatibility status](compatibility-status.md)

## Audit log

The project has not independently run a hardware audit. The owner supplied read-only ADB observations, recorded below and in the device-specific documents. Capture date, raw transcript, exact model property, fingerprint, region/channel, partition metadata, and hashes remain unavailable. No proprietary firmware or personal identifiers have been added.

## User-provided ADB observations (not independently re-run)

The owner reports ADB values: device and vendor-device codename `hanoip`; hardware and boot hardware `qcom`; board platform `sm6150`; SoC model `SM7150`; SoC manufacturer `QTI`; bootloader string `MBM-3.0-hanoip_retail-9522caba9cf-231027`; boot device `1d84000.ufshc`; Verified Boot state `green`; `ro.boot.flash.locked=1`; Android 12 / SDK 31. The slot-suffix property returned no visible value. Capture date, raw transcript, fingerprint, and an ADB-reported exact model value were not supplied. `XT2135-2` remains the project target designation, not a result in the supplied property list.

The `sm6150` board-platform report and `SM7150` SoC-model report differ from each other and from the existing Qualcomm-based project claim `SM7150-AC`. Keep all three as separate evidence labels; their relationship has not been established here. `green` is the device-reported Verified Boot state, not a project validation. `ro.boot.flash.locked=1` reports locked state through Android; no Fastboot confirmation was supplied. The failed `/proc/cpuinfo` shell command produced no hardware result.

