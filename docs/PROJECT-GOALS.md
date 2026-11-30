# Project goals and evidence policy

## Goal

Investigate the technical feasibility of running a Darwin/XNU-based system, and selected genuine Apple iOS 26 components where technically, legally, and practically possible, on the Motorola Moto G60 XT2135-2. The work begins with device characterization and source-level research. It does not assume a complete port is achievable.

## Out of scope

An Android launcher, iOS-themed ROM, fake app collection, simulated compatibility, or claim of successful iOS support without evidence. The project will not redistribute proprietary Apple firmware or binaries, create fabricated boot images, or pass synthetic logs as measurements.

## Evidence labels

| Label | Meaning |
|---|---|
| Documented | Stated in an identified primary technical source; scope and version still matter |
| Observed here | Recorded through a reproducible Lacika experiment, with device and source details |
| Upstream-reported | Reported by another named project; not reproduced by Lacika |
| Inferred | A reasoned interpretation of cited facts; alternatives may exist |
| Unknown | Evidence is not yet sufficient |
| Incompatible | A specific requirement conflicts with documented hardware/software behavior |

“Experimentally verified” is reserved for an observation on the named XT2135-2 hardware. Emulation, compile success, or a result on another model cannot verify this device.

## Scientific practice

Track a claim's source, version/date, confidence, and verification method. Keep negative results. Distinguish SoC-family capability from an actual Moto G60 implementation; device variants can differ. For fast-moving efforts such as HakiOS, cite the upstream status document and label it as the project's report.

## Deliverables

The initial deliverable is a research framework: a documented device profile, architecture overview, boot/security analysis, hardware matrix, feasibility assessment, and milestones. Future code or experiments require evidence-backed questions, safe rollback plans, and clear ownership/licensing.
