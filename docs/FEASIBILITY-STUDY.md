# Feasibility study

**Assessment date:** 2026-11-30

**Scope:** public evidence and repository review; no Moto G60 hardware experiment has been performed by Lacika.

## Findings by question

| Question | Assessment | Evidence / caveat |
|---|---|---|
| Do genuine iOS 26 binaries support the target architecture and hardware? | **Partly plausible at ISA level; platform compatibility unknown** | Qualcomm's SoC is 64-bit ARM. iOS binaries depend on ABI, platform identity, arm64/arm64e features, private frameworks, signing, and hardware services. No iOS 26 binary was run on XT2135-2. |
| Can Apple's XNU initialize Snapdragon 732G? | **Possible in principle with a port; not shown by Lacika** | Apple publishes ARM64 XNU source. Platform-specific entry, interrupt, timer, memory, IOMMU, power, and peripheral support still need implementation. |
| Can Motorola's bootloader load an experimental kernel? | **Unknown for exact variant and method** | Repository has not audited XT2135-2 bootloader policy or tested a temporary boot. Different Motorola models/SKUs are not evidence. |
| Do required Apple hardware drivers exist for Moto G60? | **No evidence of a complete set** | Android vendor/Linux sources may inform reimplementation but are not XNU drivers. GPU, display, radios, camera, audio, storage, and sensors remain open. |
| Do signing/security mechanisms add barriers? | **Yes; substantial** | Apple's trust chain and platform services are device-rooted and signed. Qualcomm secure-boot capabilities do not make the Motorola platform an Apple trust domain. |
| Can components be studied independently? | **Yes** | Source review, ABI analysis, QEMU experiments, DTB/boot audit, isolated XNU build analysis, and driver interface research are achievable without claiming a full port. |

## Important external precedent: HakiOS

As of the review date, the [HakiOS primary repository](https://github.com/oosexgang/hakios-xnu-kernel) describes open XNU with its own loader/drivers and stand-ins for Apple-closed components. Its README reports Darwin 26/27 runs in QEMU and on other Qualcomm hardware, and the project separates “seen on a phone,” “runs in QEMU,” and host-test results. This changes the general question from purely hypothetical to a demonstrated direction of research, but does not establish that untouched iOS 26 can run on any Android device, nor that the Moto G60 is compatible. HakiOS's claims are upstream claims; Lacika has not independently verified them. The README also documents that its open source tree does not contain Apple's firmware/system images.

The distinction matters: a project can boot XNU and selected Darwin userspace with substitutes and device-specific drivers without reproducing stock iOS 26, SpringBoard behavior, Apple security services, cellular functionality, or the Apple trust chain.

## Classification

1. **Technically possible in principle:** adapting ARM64 XNU/Darwin foundations to non-Apple boards, given a compatible boot handoff, platform code, drivers, userspace adaptations, and substitutes where necessary. HakiOS provides an external example on other devices.
2. **Publicly documented:** ARM64 XNU source and architecture; Snapdragon 732G family capabilities; Android image/DTB concepts; Apple's iOS secure boot architecture; XT2135-2 identity/radio declaration.
3. **Experimentally demonstrated by Lacika:** none. No build, emulator run, or hardware test has been performed in this repository.
4. **Unknown:** XT2135-2 bootloader behavior, precise device tree and peripherals, availability and portability of all needed drivers, performance/stability, exact iOS 26 ABI/service dependencies, and what subset can run.
5. **Currently infeasible as a responsible claim:** promising a stock, fully compatible, Apple-secure iOS 26 install on XT2135-2. No evidence here establishes that outcome; substantial proprietary, signing, firmware, and hardware dependencies remain.

## Initial conclusion

The responsible near-term goal is not “port iOS.” It is to audit hardware and boot interfaces, pin public source versions, build a compatibility map, and reproduce small open-source kernel/userspace experiments before any device boot attempt. An adapted Darwin/XNU research environment may be a plausible longer-term project; a genuine, full iOS 26 port remains unproven and faces severe security, driver, licensing, and platform barriers.

## Sources

- [HakiOS XNU/Darwin project (primary upstream claims)](https://github.com/oosexgang/hakios-xnu-kernel)
- [HakiOS reported Darwin 26/27 boot notes](https://github.com/oosexgang/hakios-xnu-kernel/blob/main/docs/darwin26-boot.md)
- [Apple XNU source](https://github.com/apple-oss-distributions/xnu)
- [Qualcomm Snapdragon 732G specs](https://www.qualcomm.com/smartphones/products/7-series/snapdragon-732g-mobile-platform)
- [Motorola XT2135-2 Declaration of Conformity](https://en-us.support.motorola.com/ci/fattach/get/79315385/1664922506/redirect/1/filename/XT2135-2_Moto%2BG60%2BVision%2BMC38C%2BRED%2BDoC.pdf)
- [Apple boot process](https://support.apple.com/guide/security/boot-process-for-iphone-and-ipad-devices-secb3000f149/web)
- [Android boot image format](https://source.android.com/docs/core/architecture/bootloader/boot-image-header)
