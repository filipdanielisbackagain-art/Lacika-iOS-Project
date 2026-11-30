# Roadmap

Milestones are evidence-based. A phase completes only when its criteria are recorded in the repository; elapsed time or a successful compile alone does not count.

| Phase | Work | Measurable completion criteria | Status |
|---|---|---|---|
| 1 — Repository foundation | Structure, scope, evidence rules, initial architecture notes | Required tree exists; sources are linked; no unsupported compatibility claim | Complete (documentation foundation only) |
| 2 — Moto G60 hardware audit | Identify exact variant, software channel, DTB, partitions, boot headers, peripherals | Inventory cites primary sources and an XT2135-2 device capture; unknowns explicitly enumerated | Not started |
| 3 — iOS 26 and Darwin research | Map public Darwin/XNU components and proprietary boundaries | Component map cites Apple sources; platform-specific gaps are listed | In progress (initial notes) |
| 4 — XNU and ARM64 investigation | Analyze XNU target configuration, entry assumptions, MMU/interrupt/CPU requirements | Written porting gap analysis tied to source revision and Moto DTB; no claim based on ISA alone | Not started |
| 5 — Boot architecture investigation | Understand Motorola chain, fastboot capabilities, verified boot, Android image formats | Exact model's documented boot paths and a verified recovery procedure are recorded; no image flashed | Not started |
| 6 — Hardware compatibility research | Map peripherals, firmware, interfaces, driver sources and dependencies | Every matrix row has a cited evidence pointer and conservative status; verification only after test | Not started |
| 7 — Experimental prototype feasibility | Decide whether a minimal, lawful, recoverable prototype is justified | Reviewable design and test plan; prerequisites and stop conditions; no release claim | Not started |
| 8 — Testing and documentation | Run approved experiments, preserve logs, update status | Reproducible logs, hashes, device details, failures, and docs reviewed; matrix matches results | Not started |

See [project goals](docs/PROJECT-GOALS.md), [feasibility](docs/FEASIBILITY-STUDY.md), and [compatibility matrix](architecture/COMPATIBILITY-MATRIX.md).
