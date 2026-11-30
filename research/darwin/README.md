# Darwin and XNU Research

This directory records research into the open-source Darwin components relevant to the Lacika project. It is an architecture study, not evidence that a Darwin kernel or iOS userspace boots on the Motorola Moto G60.

## Documents

- [Darwin architecture](darwin-architecture.md) — the relationship between Darwin, XNU, and higher-level Apple operating-system components.
- [XNU internals](xnu-internals.md) — public XNU source-tree structure and major kernel subsystems.
- [ARM64 platform requirements](arm64-platform-requirements.md) — generic ARM64 mechanisms versus board-specific bring-up work.
- [iOS 26 platform boundaries and security](ios-26-platform-boundaries.md) — what public sources establish, what remains proprietary or device-specific, and why Apple security infrastructure matters.
- [HakiOS reference architecture](../related-projects/hakios-reference-architecture.md) — public HakiOS kernel, loader, UEFI, driver, filesystem, userspace, build, and device-porting approaches.

## Evidence policy

Use Apple's public source and documentation as primary evidence. Use other porting projects as engineering references, not proof of compatibility. Distinguish source-code availability from a supported product configuration. A source tree containing ARM64 code does not establish support for an arbitrary ARM64 SoC, boot chain, board, or peripheral set.

All device-specific compatibility claims remain **Unknown** until supported by reproducible evidence for the exact Moto G60 variant (XT2135-2).

## Primary references

- [Apple Open Source — XNU](https://github.com/apple-oss-distributions/xnu)
- [Apple Kernel Architecture Overview (archived documentation)](https://developer.apple.com/library/archive/documentation/Darwin/Conceptual/KernelProgramming/Architecture/Architecture.html)
- [Apple Platform Security](https://support.apple.com/guide/security/welcome/web)
- [HakiOS XNU kernel repository](https://github.com/oosexgang/hakios-xnu-kernel)

## Status

Research documentation only. No XNU build, boot attempt, driver port, or iOS 26 execution test has been performed by this project.
