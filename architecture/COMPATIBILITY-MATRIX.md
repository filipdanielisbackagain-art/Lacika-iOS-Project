# Compatibility matrix

Status vocabulary: **Unknown**, **Under investigation**, **Potentially compatible**, **Incompatible**, **Experimentally verified**. “Potentially compatible” is a reasoned possibility, never a test result. “Experimentally verified” requires reproducible Lacika evidence on XT2135-2.

| Capability | Status | Basis / evidence needed |
|---|---|---|
| ARM64 instruction execution | Potentially compatible | Qualcomm documents a 64-bit CPU; capture exact architecture features. |
| XNU ARM64 source/build baseline | Under investigation | Apple publishes ARM64 source; select an exact compatible release/configuration and build. |
| XNU board initialization | Unknown | Requires matching memory map, timers, interrupt controller, SMP and power paths. |
| Motorola bootloader handoff | Unknown | Exact SKU/bootloader, unlock state, image format and temporary boot behavior not tested. |
| Apple secure boot on Qualcomm/Motorola | Incompatible as an assumed trust chain | Apple's chain is rooted in Apple hardware/signatures; no evidence XT2135-2 is an Apple trust domain. A custom research chain is a different system. |
| Display and touch | Unknown | Exact panel/controller and driver paths not identified. |
| Adreno 618 GPU / Metal | Unknown | No Lacika XNU driver/runtime backend; API marketing support does not prove Metal. |
| Wi-Fi / Bluetooth | Unknown | Exact combo chip, transport, firmware and compatible drivers not confirmed. |
| Audio / camera | Unknown | Codec/DSP and sensor/ISP pipelines not mapped. |
| USB / storage | Unknown | Controller/medium, DMA/IOMMU and XNU drivers not audited. |
| Sensors / GNSS / NFC | Unknown | Exact parts, bus paths, firmware and drivers not identified. |
| Darwin userspace | Unknown | ABI, loader, libraries, service and filesystem requirements not tested. |
| iOS 26 frameworks / SpringBoard | Unknown | Private dependencies, platform identity, entitlements, signatures, and services unresolved. |
| Full, unmodified iOS 26 port | Unknown | No evidence here establishes a working or Apple-secure iOS installation on this device; see the feasibility assessment. |

External HakiOS reports of Darwin 26/27 on other hardware are relevant precedent but do not change any XT2135-2 row to verified. Update this table only with linked evidence and exact test metadata. Device-specific detail is in [Moto G60 status](../device/motorola/moto-g60/compatibility-status.md).

## User-provided device audit (not project-run)

ADB observations supplied by the owner report Android 12 / SDK 31, Verified Boot state `green`, and `ro.boot.flash.locked=1` (Android reports a locked bootloader). The slot-suffix property returned no visible value. These reports do not establish Fastboot confirmation, image acceptance, a boot route for XNU, or a physical compatibility test. No row above is marked experimentally verified by this evidence.

