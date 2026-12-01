# Lacika-iOS-Project

**Research target:** Apple iOS 26 / Darwin 26

**Device target:** Motorola moto g60 vision (XT2135-2, `hanoip`)

**Project state:** research foundation; no Moto G60 port or compatibility has been demonstrated by this project.

Lacika is an operating-system research project examining what it would take to bring Darwin/XNU-derived components and selected genuine Apple system components to non-Apple ARM64 hardware. The initial device is the Moto G60. This repository records evidence, assumptions, experiments, and failures; it does not claim that iOS 26 can be installed or run on this device.

> **Evidence rule:** “ARM64” describes an instruction-set family, not a complete platform contract. A compatible kernel, boot protocol, hardware description, drivers, firmware, userspace ABI, and security model are all required. A result is marked verified only when this project records a reproducible test on the named hardware.

## Current assessment

- **Documented:** Apple publishes XNU source and describes it as a Mach/BSD hybrid with IOKit; XNU has ARM64 source. Qualcomm documents the Snapdragon 732G and Adreno 618.
- **Demonstrated elsewhere:** HakiOS publicly reports Darwin 26/27 work on other Qualcomm devices and QEMU. These are upstream project reports, not tests of Lacika or XT2135-2. See [feasibility](docs/FEASIBILITY-STUDY.md) and the [HakiOS reference architecture](research/related-projects/hakios-reference-architecture.md).
- **Unknown here:** bootloader behavior on this exact SKU, usable XNU platform support, every hardware driver, and whether required iOS 26 userspace components can run with acceptable fidelity.
- **Not a goal:** an iOS-style launcher, themed Android ROM, fake app set, or fabricated boot image/report.

## Start here

- [Project goals and evidence policy](docs/PROJECT-GOALS.md)
- [Feasibility study](docs/FEASIBILITY-STUDY.md)
- [Device profile](device/motorola/moto-g60/README.md)
- [Architecture overview](architecture/OVERVIEW.md)
- [Darwin research index](research/darwin/README.md)
- [Darwin architecture](research/darwin/darwin-architecture.md)
- [XNU internals](research/darwin/xnu-internals.md)
- [ARM64 platform requirements](research/darwin/arm64-platform-requirements.md)
- [iOS 26 platform boundaries](research/darwin/ios-26-platform-boundaries.md)
- [HakiOS reference architecture](research/related-projects/hakios-reference-architecture.md)
- [Darwin on Qualcomm compatibility notes](research/compatibility/darwin-on-qualcomm.md)
- [Roadmap](ROADMAP.md)
- [Contributing](CONTRIBUTING.md)
- [License and proprietary-material notice](LICENSE-NOTICE.md)

## Research status

| Area | Status | Evidence |
|---|---|---|
| Device identity, SoC family, GPU | Documented | Motorola declaration; Qualcomm product brief |
| Device memory map and boot chain | Under investigation | Requires exact XT2135-2 stock DTB, boot image metadata, and controlled device inspection |
| ARM64/XNU source availability | Documented | Apple XNU source repository |
| XNU on this board | Unknown | No Lacika build or boot test |
| Display, touch, storage, radios, audio, camera | Unknown | No Lacika driver tests |
| iOS 26 system component compatibility | Unknown / restricted | Public source and platform documentation are incomplete; proprietary parts remain unavailable |

See the [compatibility matrix](architecture/COMPATIBILITY-MATRIX.md) for the complete, conservative status list.

## Repository map

`docs/` explains platform architecture, security, boot, drivers, and feasibility. `device/motorola/moto-g60/` records facts and questions for this exact target. `research/` contains primary-source notes, architecture studies, related-project analysis, experiments, and logs by topic. `architecture/` tracks system boundaries and compatibility. `scripts/` and `tests/` document future tooling and verification; no flashing or boot-image fabrication scripts are included.

## Scope and safety

This is not affiliated with Apple, Motorola, or Qualcomm. Do not redistribute Apple firmware, proprietary binaries, private keys, or vendor firmware. Do not test boot experiments on a primary device. Preserve the stock boot path and recoverability; document exact commands, hashes, device variant, and outcomes before any hardware claim. See [development rules](CONTRIBUTING.md).

## User-provided Moto G60 ADB observations

The owner supplied read-only ADB results from a Moto G60 reporting the community codename `hanoip`, `ro.product.vendor.device=hanoip`, `ro.boot.hardware=qcom`, board platform `sm6150`, SoC model `SM7150`, SoC manufacturer `QTI`, bootloader string `MBM-3.0-hanoip_retail-9522caba9cf-231027`, boot device `1d84000.ufshc`, Verified Boot state `green`, `ro.boot.flash.locked=1`, Android 12, and SDK 31. The capture date, raw transcript, build fingerprint, and independently confirmed exact SKU were not supplied here. These are device-reported observations, not independently re-run tests or a complete hardware specification. `green` is the reported Verified Boot property; `flash.locked=1` means Android reports a locked bootloader. The project’s documented SoC claim `SM7150-AC` remains distinct from the ADB SoC model `SM7150`; the `sm6150` board-platform string is also recorded as reported. Their relationship is unresolved; no explanation is inferred. The boot-slot suffix had no visible value. A malformed SDK-property attempt and the `/proc/cpuinfo` shell syntax error are not hardware evidence.

These observations do not establish boot-image acceptance, an alternative boot path, a working XNU/Darwin port, or any physical driver functionality.


## Sources and freshness

Primary references are linked in the relevant documents. Claims made by HakiOS are attributed as HakiOS project reports and are not independently reproduced by Lacika. Information last reviewed **2026-11-30**; device software variants and upstream project status may change.
