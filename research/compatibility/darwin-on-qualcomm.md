# Darwin/XNU on Qualcomm ARM64: Initial Compatibility Questions

## Purpose

This document frames the work needed to investigate Darwin/XNU on a Qualcomm-based smartphone. It is not a claim that XNU already supports the Snapdragon 732G or the Motorola Moto G60.

## Known project target

- Device: Motorola Moto G60
- Model: XT2135-2
- SoC: Qualcomm Snapdragon 732G (project's documented target; exact board configuration still needs primary-source and device verification)
- GPU: Adreno 618 (documented product family; exact driver path remains unverified)
- CPU architecture: ARM64-capable platform, subject to exact device audit

See the device profile and hardware audit for source provenance and variant-specific evidence.

## Compatibility matrix

| Requirement | What must be demonstrated | Current status |
|---|---|---|
| ARM64 instruction support | Selected XNU revision builds for the required ARM64 configuration and uses supported CPU features | Partial — XNU has ARM64 source; exact SoC support is unproven |
| Kernel entry/boot protocol | XT2135-2 boot chain can hand off to a correctly packaged experimental kernel | Unknown |
| CPU initialization | Required CPU registers, exception state, cache and coherency setup are supported | Unknown |
| Memory map/MMU | RAM and reserved regions are described correctly and can be mapped safely | Unknown |
| Interrupt controller | Interrupt controller is identified and supported by adapted kernel code | Unknown |
| Timers and clocks | Suitable timer and clock sources are initialized | Unknown |
| SMP | Secondary CPU cores can be started and coordinated | Unknown |
| Console/debug | A reliable early logging path is available | Unknown |
| Storage | Boot and root storage controllers have usable drivers | Unknown |
| Display/touch | Panel, display pipeline, and touch controller have usable drivers | Unknown |
| GPU | Adreno 618 has a compatible graphics stack; kernel access alone is insufficient | Unknown |
| Audio/radios/cameras/sensors | Each peripheral has supported drivers, firmware, and user-space integration | Unknown |
| iOS user space | Required libraries, launch services, frameworks, and system components are available and compatible | Unknown |
| Apple security chain | Required Apple-specific trust and signing components are available on non-Apple hardware | Blocked for a faithful reproduction of Apple's device-specific chain; alternative research security model would be a separate project |

## Main engineering barriers

1. **Platform bring-up:** XNU's generic ARM64 code must be connected to the exact board's boot protocol, interrupt controller, timers, memory layout, and CPU startup mechanism.
2. **Driver coverage:** Smartphone functionality depends on many platform-specific devices and firmware interfaces. Android/Linux drivers are not automatically XNU drivers.
3. **User-space completeness:** Booting a kernel does not provide iOS frameworks, services, applications, or a compatible system image.
4. **Apple-specific security:** iPhone secure boot depends on Apple hardware trust anchors and signed components. A non-Apple device cannot be presumed to reproduce that chain.
5. **Evidence quality:** Community claims about other Qualcomm devices are useful leads, not proof for XT2135-2.

## Recommended evidence-gathering order

1. Complete the read-only XT2135-2 ADB audit.
2. Identify the exact stock firmware and matching device tree/kernel source revision.
3. Document boot image format, bootloader behavior, and hardware description.
4. Pin an XNU source revision and trace its ARM64 platform initialization.
5. Build a requirement-by-requirement gap analysis.
6. Do not attempt booting until a test strategy, recovery path, and exact image/partition understanding exist.

## References

- [Apple XNU source](https://github.com/apple-oss-distributions/xnu)
- [Apple Platform Security](https://support.apple.com/guide/security/welcome/web)
- [Arm Architecture documentation](https://developer.arm.com/documentation/)
- [Linux ARM64 boot protocol](https://docs.kernel.org/arch/arm64/booting.html) — comparison reference only, not an XNU specification.
