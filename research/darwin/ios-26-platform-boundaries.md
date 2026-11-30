# iOS 26 Platform Boundaries and Security

## Scope and evidence limits

This document records publicly supportable platform-level observations relevant to iOS 26 research. It does not claim access to Apple's complete iOS 26 source tree, private implementation details, signing infrastructure, firmware, or proprietary drivers.

The open-source XNU repository is an important reference for kernel research, but it is not the complete iOS operating system.

## Darwin/XNU versus the complete iOS platform

A functioning iOS device requires more than a kernel. The complete platform includes user-space services, frameworks, applications, hardware drivers, firmware, security infrastructure, and device-specific integration.

Some components and interfaces are publicly documented or open source; others are proprietary, restricted, hardware-bound, or unavailable for independent reproduction. Availability of a public source component does not grant rights to redistribute proprietary Apple binaries or firmware.

## Secure boot and code integrity

Apple's Platform Security documentation describes a chain of trust for iPhone and iPad startup. Boot components are cryptographically verified, and the chain includes bootloaders, the kernel, kernel extensions, and cellular baseband firmware. Apple also documents protections for system software and updates.

This has direct implications for non-Apple hardware research:

- The Moto G60 does not contain Apple's device-specific boot ROM, trust anchors, or Apple Secure Enclave implementation.
- Apple's signed firmware and boot components cannot be assumed to run on Qualcomm hardware.
- Reproducing or bypassing Apple's security model is not a substitute for implementing a lawful, technically sound platform.
- A custom experimental kernel would need a boot path supported by the target device and a clearly defined security model of its own.

Do not attempt to extract private keys, defeat security controls, or redistribute Apple firmware.

## Filesystem and user-space dependencies

Apple documents APFS as the filesystem used by most Apple device storage, with platform-specific variations. A non-Apple port would need a compatible filesystem implementation and a complete understanding of the expected system-volume layout and semantics. Public documentation alone does not provide a ready-to-use iOS system image.

A kernel that starts successfully is still far from a usable iOS environment. It would need a compatible root filesystem, process-launch mechanism, libraries, services, and hardware support. Public XNU source alone does not supply the complete iOS userspace.

## Project-specific conclusions

| Question | Current assessment |
|---|---|
| Is XNU source publicly available? | Confirmed |
| Does the public XNU project include ARM64 code? | Confirmed |
| Does public XNU source equal the full iOS 26 source tree? | No |
| Are Apple's iPhone secure-boot components generic Qualcomm components? | No; they are part of Apple's device-specific trust chain |
| Can iOS 26 proprietary services and drivers be assumed available? | No |
| Has Lacika booted XNU or iOS 26 on XT2135-2? | No |

## References

- [Apple Platform Security](https://support.apple.com/guide/security/welcome/web)
- [Apple Platform Security — PDF guide](https://help.apple.com/pdf/security/en_US/apple-platform-security-guide.pdf)
- [Apple XNU source](https://github.com/apple-oss-distributions/xnu)
- [Apple Files and Directories overview](https://developer.apple.com/documentation/technologyoverviews/files-and-directories)
- [Apple Kernel Architecture Overview (archived)](https://developer.apple.com/library/archive/documentation/Darwin/Conceptual/KernelProgramming/Architecture/Architecture.html)
