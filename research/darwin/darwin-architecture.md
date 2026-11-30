# Darwin Architecture

## Scope

Darwin is the foundational operating-system technology underlying Apple's operating-system family. Apple's archived kernel architecture documentation describes Darwin as including the kernel and core open-source operating-system components, while higher-level Apple operating-system products add frameworks, services, applications, and platform-specific integration.

For this project, “Darwin” must not be used as a synonym for the complete iOS product. Public Darwin/XNU source availability does not provide the full iOS platform or its proprietary components.

## Major layers

A useful high-level model is:

1. **Hardware and platform firmware** — processor, memory, interrupt controller, timers, storage, buses, firmware, and the platform's boot chain.
2. **XNU kernel** — the kernel combining Mach, BSD, and IOKit-related facilities, plus platform-specific code.
3. **Kernel and user-space drivers** — mechanisms that expose hardware functionality to the operating system. Availability and interfaces vary by platform.
4. **Core user space** — process launch, system services, libraries, filesystem utilities, and other operating-system components.
5. **Apple platform frameworks and services** — higher-level APIs, graphics, media, security, and device-specific services that form part of the complete Apple platform.

This is a conceptual layering model, not a complete or authoritative iOS 26 boot diagram.

## XNU's role

Apple's public XNU README describes XNU as a hybrid kernel combining Mach, components derived from BSD, and IOKit driver infrastructure. The source tree separates major areas such as:

- `osfmk/` — Mach-oriented kernel subsystems.
- `bsd/` — BSD-derived kernel subsystems.
- `iokit/` and `libkern/` — IOKit and supporting kernel facilities (directory details can evolve between source releases).
- `pexpert/` — platform-specific and machine-dependent support.
- `libsyscall/` — user-space system-call interface support.
- `security/` — kernel security policy and related facilities.

Consult the checked-out source revision before relying on exact paths or build targets.

## Why this matters for Moto G60

The Moto G60 is not an Apple-designed platform. Even if its processor implements ARM64, a usable system would still need a working boot handoff, platform initialization, memory description, interrupt and timer support, storage access, and drivers for the actual board.

A kernel that compiles for ARM64 is not automatically bootable on the Snapdragon 732G platform. Nor does a running XNU kernel imply that iOS frameworks, services, signing requirements, or hardware-dependent services are available.

## Project conclusions

- **Documented:** XNU is a central open-source kernel component of Darwin.
- **Documented:** Darwin is not equivalent to the complete iOS product.
- **Unknown:** whether an appropriately adapted XNU can initialize the exact XT2135-2 platform.
- **Unknown:** whether the proprietary and platform-specific components needed for an iOS-like user experience can be obtained or replaced lawfully and technically.

## References

- [Apple Open Source — XNU repository and README](https://github.com/apple-oss-distributions/xnu)
- [Apple: Kernel Architecture Overview](https://developer.apple.com/library/archive/documentation/Darwin/Conceptual/KernelProgramming/Architecture/Architecture.html)
- [Apple Open Source](https://opensource.apple.com/)
