# XNU Internals: Public Source Overview

## What XNU is

Apple's public XNU project describes XNU as a hybrid kernel combining the Mach kernel, BSD-derived components, and IOKit driver infrastructure. The name is commonly expanded as “X is Not Unix.” XNU is used in Apple's operating-system family, but the public repository is not a complete source release of iOS.

Primary source: [apple-oss-distributions/xnu](https://github.com/apple-oss-distributions/xnu).

## Major subsystem roles

### Mach (`osfmk/`)

Mach-origin kernel facilities include core abstractions for tasks and threads, virtual memory, inter-process communication, scheduling, and low-level processor support. The exact implementation and platform integration must be studied in the selected XNU revision.

### BSD (`bsd/`)

The BSD portion provides important Unix/POSIX-facing kernel functionality, including process and file-related interfaces, networking, and system-call behavior. It works together with Mach rather than forming a separate bootable kernel.

### IOKit and driver support

IOKit provides a C++-based driver framework in Apple's XNU ecosystem. Driver availability is not universal across hardware: a driver must match the relevant device, bus, firmware, operating-system interfaces, and platform configuration. Apple-specific drivers cannot be presumed to support Qualcomm peripherals.

### Platform expert code (`pexpert/`)

Platform-specific code handles machine-dependent details. This is especially important for a non-Apple port: generic kernel subsystems still depend on correct platform initialization and hardware descriptions.

### Security and supporting libraries

The source tree also includes security-related code and support libraries, including syscall interface components. Their presence does not provide every userspace library, signing service, trust anchor, or proprietary Apple service needed by iOS.

## Source-tree orientation

The public XNU README identifies these notable areas:

| Path | General role |
|---|---|
| `osfmk/` | Mach kernel subsystems |
| `bsd/` | BSD-derived kernel subsystems |
| `pexpert/` | Platform-specific support |
| `libkern/` | Kernel support and IOKit-related facilities |
| `libsyscall/` | System-call interface support |
| `security/` | Kernel security-related implementation |
| `tools/` | Development, debugging, and testing tools |

This is a high-level guide; names and contents can change between XNU revisions.

## Buildability is not portability

The XNU README documents build configuration options and architecture targets. A successful build would prove only that a particular source/configuration/toolchain combination compiled. It would not prove:

- that the image follows the Moto G60 bootloader's expected format;
- that its entry point and boot arguments are correct;
- that the kernel can discover and map the device's memory;
- that interrupt controllers, timers, clocks, and buses work;
- that required storage and console drivers exist;
- that the kernel can start a compatible user space.

The public README also references Apple SDK/KDK inputs and build configurations. Do not assume an ordinary Linux or Windows environment can reproduce Apple's full internal product build.

## Recommended future source investigation

When the project is ready for source-level work:

1. Pin a specific public XNU commit and record its SHA.
2. Inspect ARM64-specific source and configuration for that revision.
3. Trace the platform initialization path used by supported Apple ARM64 targets.
4. Identify assumptions about Apple boot protocols, firmware, device trees, and hardware.
5. Compare each assumption with verified Moto G60 evidence.
6. Keep any experimental changes on a separate branch and never test by overwriting the phone's stock boot path.

## References

- [Apple XNU source](https://github.com/apple-oss-distributions/xnu)
- [XNU README](https://github.com/apple-oss-distributions/xnu/blob/main/README.md)
- [Apple Kernel Architecture Overview](https://developer.apple.com/library/archive/documentation/Darwin/Conceptual/KernelProgramming/Architecture/Architecture.html)
