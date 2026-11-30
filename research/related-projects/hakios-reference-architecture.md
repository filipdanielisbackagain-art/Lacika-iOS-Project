# HakiOS Reference Architecture and Porting Lessons

## Purpose and attribution

This document studies the public [HakiOS XNU kernel repository](https://github.com/oosexgang/hakios-xnu-kernel) and its published porting/build documentation as an engineering reference for Lacika.

HakiOS is an independent project. Its implementation, code, configuration, and test results belong to that project and its contributors. This document records architectural observations and links to upstream sources; it does not copy HakiOS source code, claim that Lacika has implemented these components, or imply endorsement or affiliation.

**Important:** HakiOS's published phone work is not a Moto G60 port. Its porting documentation identifies the POCO X5 Pro 5G / `redwood` as a reference phone using Qualcomm SM7325 / Snapdragon 778G. Lacika targets the Motorola Moto G60 XT2135-2 / Snapdragon 732G. Similar Qualcomm ancestry does not make the boards, device trees, firmware, drivers, or UEFI interchangeable.

## What HakiOS describes

The current HakiOS kernel README identifies its upstream kernel base as Apple's XNU `xnu-12377.121.6`, associated by that project with Darwin 26/27. The project adds its own loader, drivers, and stand-ins for closed Apple components. Its README reports Darwin 27.2 and Darwin 26.6.2 user-interface boots on a Qualcomm phone and separate QEMU results; these are HakiOS project reports, not Lacika tests.

Primary upstream references:

- [HakiOS kernel repository](https://github.com/oosexgang/hakios-xnu-kernel)
- [HakiOS README](https://github.com/oosexgang/hakios-xnu-kernel/blob/common/README.md)
- [HakiOS source layout](https://github.com/oosexgang/hakios-xnu-kernel/blob/common/Documentation/layout.md)
- [HakiOS porting guide](https://github.com/oosexgang/hakios-xnu-kernel/blob/common/Documentation/porting.md)
- [HakiOS build guide](https://github.com/oosexgang/hakios-xnu-kernel/blob/common/Documentation/building.md)
- [HakiOS FAQ](https://hackios-web.vercel.app/en/faq)
- [HakiOS device-porting guide](https://hackios-web.vercel.app/en/docs/porting)

## Component inventory

| Layer | HakiOS approach described publicly | What Lacika can learn |
|---|---|---|
| Kernel base | Pins a specific Apple XNU release and maintains topic patches/overlays instead of treating a random XNU checkout as a finished port. | Pin an exact upstream revision; keep Lacika changes separate, reviewable, and reproducible. |
| ARM64 platform | Adds ARM64 CPU/platform support, PSCI-based secondary CPU startup, GICv3 support, board identification, and platform-specific boot data. | A generic ARM64 target is not enough; identify the Moto G60 boot contract and platform devices first. |
| Loader | Builds a custom UEFI application that locates a payload, prepares an Apple-format device tree and `boot_args`, selects kernel memory, and transfers control to XNU. | Treat loader and kernel handoff as a separate engineering subsystem. Do not assume Android's normal boot image is an XNU loader. |
| UEFI | Uses Project Silicium's Mu-Silicium UEFI port for supported phones; the UEFI integration and phone-specific platform data are separate from the generic kernel loader. | Investigate whether a suitable UEFI implementation exists for the exact XT2135-2 boot chain. |
| Boot packaging | Packs UEFI and kernel payloads into an Android-compatible image intended for `fastboot boot`. The documented approach runs from RAM. | Understand the exact Motorola bootloader format and memory handoff before designing any image. |
| Board description | Keeps board-specific `board.dts` and SoC `soc.dtsi` data, generated board tables, and per-board feature selection. | Create a verified Moto G60 hardware description; never reuse Redwood addresses or pins. |
| Drivers | Implements hardware drivers separately and enables them one at a time through board features and boot arguments. Includes display, touch, buttons, thermal, CPU frequency, GPU, storage, audio, battery, Wi-Fi, Bluetooth, camera, and modem work. | Build a driver gap matrix and validate each peripheral independently. Linux/Android drivers are evidence sources, not drop-in XNU drivers. |
| IOKit compatibility | Provides stand-ins for closed Apple kernel-extension interfaces used by the port. | Document missing interfaces explicitly; a stand-in is not Apple's original implementation. |
| Filesystems | The current repository README/layout describes HakiOS APFS read/write support and an in-memory filesystem. | Filesystem support is a distinct kernel subsystem and needs its own tests. Do not assume a filesystem port makes an iOS root image available. |
| Security/crypto | Describes a crypto provider and an AMFI stand-in for the open kernel. | Treat these as compatibility substitutes with a separately documented security model, not Apple's Secure Enclave or full iPhone trust chain. |
| Early userspace | Includes its own first-stage programs, init, and a small C library before/alongside the Darwin user space. | A kernel boot is not a complete operating system; document the user-space startup chain separately. |
| Darwin user-space images | Provides tools to unpack user-supplied Apple IPSW content and construct the Darwin image/libraries. HakiOS states Apple firmware, IPSW files, and system images are not stored in its repository. | Keep proprietary inputs user-supplied and outside Lacika's repository. Do not redistribute Apple images or firmware. |
| Higher-level components | Lists separate work for Metal, Apple ID, keystore, camera, audio, brightness, wallpaper, status bar, and tweaks. | These are independent integration projects; their presence in a source tree does not mean they are complete or working on Moto G60. |
| Tests | Has host-side tests, QEMU tests, syntax/build checks, board validation, and separate on-device test runs/logs. | Establish testable milestones before any physical-device experiment. Distinguish host tests, QEMU tests, and hardware-confirmed results. |

## Device-porting method described by HakiOS

The public porting guide's order is especially useful:

1. **Collect the phone's own data.** Obtain the live device tree (including applied overlays), identify the active panel, inspect the matching vendor kernel source for hardware register information, and locate required firmware on the same phone.
2. **Describe the SoC and board.** Separate SoC-wide facts from model-specific wiring and peripherals. Compare generated values against the phone's own device tree.
3. **Port UEFI.** Establish the phone-specific UEFI platform, memory map, and firmware integration.
4. **Boot with phone drivers disabled.** First prove the loader and kernel can start and reach early userspace using the UEFI framebuffer.
5. **Enable hardware incrementally.** Add one feature at a time, beginning with low-risk read-only inspection where available. Record exact logs and expected behavior.
6. **Test and publish evidence.** Keep per-feature status tied to a specific device and reproducible observation.

This is a research sequence, not a ready-made set of commands for the Moto G60. HakiOS tools, board schemas, boot arguments, and drivers are specific to HakiOS and must not be copied into Lacika as if they were compatible.

## Build environment observations

HakiOS's current build guide documents Linux and macOS workflows. Its kernel build needs a suitable toolchain and Apple SDK/Mach-O build inputs; its current guide calls for clang 19 or newer on Linux, Python 3.12+, and either Theos/cctools or suitable LLVM Mach-O tools with an iPhoneOS SDK. The UEFI loader uses clang and lld. Exact requirements can change with the upstream revision.

This is not a promise that Lacika can be built in an Android phone environment or with the same commands. We should first choose and pin our own source revisions and build environment.

## What we should investigate for Moto G60

| HakiOS subsystem / input | Lacika action | Current status |
|---|---|---|
| XNU release and patches | Select a revision deliberately and compare its ARM64/platform assumptions with the target. | Research only |
| Moto G60 live device tree | Capture the exact XT2135-2 tree and preserve its provenance/hash. | Pending device audit |
| SoC and board files | Derive Moto G60-specific data; compare against matching Motorola kernel sources. | Pending |
| UEFI / loader feasibility | Establish bootloader unlock state, supported boot path, UEFI feasibility, memory map, and recovery plan. | Unknown |
| Display and input | Identify panel, display path, touch controller, and required drivers from the exact device tree. | Unknown |
| Storage | Identify UFS/eMMC controller and safe read-only access strategy. | Unknown |
| GPU | Identify the exact Adreno generation, firmware dependencies, and a realistic driver path. | Unknown |
| Audio, radios, camera, sensors | Inventory each subsystem and its firmware/interface dependencies. | Unknown |
| Security and user space | Define which open components can be built and which Apple-specific services are unavailable or out of scope. | Research only |

## Critical differences and cautions

- HakiOS's Redwood/SM7325 reference configuration is not the Moto G60 configuration. Do not copy its register addresses, pin assignments, panel nodes, memory map, UEFI files, or driver enablement.
- A kernel that compiles is not evidence that the loader can start it on the phone.
- A loader that starts is not evidence that XNU can initialize all CPUs or devices.
- A kernel boot is not evidence that Darwin user space starts.
- A home screen on another Qualcomm phone or in QEMU is not evidence of compatibility with XT2135-2.
- “Runs from RAM” does not remove the need for a tested recovery path, a correct bootloader protocol, or careful handling of device-specific firmware.
- Never commit proprietary Apple IPSW contents, system images, firmware, private keys, or extracted vendor firmware. Keep hashes and provenance for lawful local artifacts without publishing the artifacts themselves.

## Lacika research decision

HakiOS is a useful architectural reference, not a binary dependency or a porting shortcut. The next Lacika milestone should be a read-only Moto G60 hardware audit and source-provenance record. After that, we can compare the actual device tree and Motorola kernel sources against the platform requirements in [ARM64 platform requirements](../darwin/arm64-platform-requirements.md) and [Darwin on Qualcomm compatibility notes](../compatibility/darwin-on-qualcomm.md).

No HakiOS code has been imported into Lacika. No Lacika kernel, loader, UEFI port, driver, image, or on-device boot has been built or tested as a result of this research.
