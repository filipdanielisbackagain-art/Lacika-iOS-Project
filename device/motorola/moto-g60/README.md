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

No hardware audit has been performed by this project. A future audit should record the physical model label, `ro.boot.hardware.sku`, build fingerprint, bootloader state, exact region/channel, and hashes of read-only captures. Exclude proprietary firmware and identifying data from Git.
