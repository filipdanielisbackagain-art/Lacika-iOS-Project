# Compatibility status: Moto G60 XT2135-2

Statuses: **Unknown**, **Under investigation**, **Potentially compatible**, **Incompatible**, **Experimentally verified**. Verification is project- and exact-device-specific. No item is currently verified.

| Subsystem / requirement | Status | Evidence and next question |
|---|---|---|
| ARM64 instruction execution | Potentially compatible | Qualcomm lists a 64-bit CPU. Need exact features, entry-state and ABI match; this is not OS compatibility. |
| XNU ARM64 compilation | Under investigation | Apple publishes ARM64 XNU. No Moto-target configuration or build has been attempted. |
| XNU initialization on SM7150-AC | Unknown | Need memory, interrupt, timer, SMP, power and device-tree integration. |
| Motorola bootloader temporary kernel load | Unknown | No exact XT2135-2 bootloader audit or test. |
| Secure boot / signature acceptance | Unknown | Read exact unit state and Motorola policy; Apple-signed image trust is not established. |
| Display output | Unknown | Exact panel/controller/boot framebuffer and compatible driver unknown. |
| Touch | Unknown | Controller, transport, firmware and driver unknown. |
| Adreno 618 acceleration / Metal | Unknown | No XNU driver/backend or target test; graphics API feature list is not Metal support. |
| Wi-Fi | Unknown | Module, firmware and XNU driver unknown. |
| Bluetooth | Unknown | Controller, transport, firmware and XNU driver unknown. |
| Audio | Unknown | Codec/DSP chain and driver unknown. |
| Camera | Unknown | Sensor/ISP/calibration/firmware stack unknown. |
| USB | Unknown | Device controller/role and XNU support not audited. |
| Storage | Unknown | Exact medium/controller/partition layout and driver not audited. |
| Sensors / GNSS / NFC | Unknown | Exact chips, firmware, and driver mapping unknown. |
| Cellular modem | Unknown | Baseband firmware/interface and Apple telephony dependencies unavailable/unresearched. |
| Core Darwin boot/userspace | Unknown | Requires kernel, loader, ABI, filesystem, init and service integration. |
| SpringBoard/UIKit/iOS 26 services | Unknown | Platform/signing/private-service dependencies not demonstrated on this device. |

See [the central matrix](../../../architecture/COMPATIBILITY-MATRIX.md) for project-wide status and update guidance.
