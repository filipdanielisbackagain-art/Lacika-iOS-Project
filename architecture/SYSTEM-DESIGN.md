# System design: research decomposition

## Initial design posture

No system design is committed to hardware yet. The first engineering output is a version-pinned compatibility model. If a later prototype is justified, start with the narrowest testable layer and preserve an explicit distinction between Apple's original components and project-written substitutes.

## Candidate investigation layers

| Layer | Investigation artifact | Gate before proceeding |
|---|---|---|
| Board facts | Exact SKU/build, DTB, boot and peripheral inventory | Source and device identity recorded; proprietary dumps kept out of repo |
| Boot interface | State handed to a kernel, memory map, console, DTB and image format | Exact bootloader behavior documented; stock restore plan confirmed |
| Kernel | Pinned XNU source/configuration, architecture and board gaps | Reproducible host build analysis and reviewed patch scope |
| Minimal userspace | Loader, filesystem, init/service expectations, syscall/ABI tests | Testable without Apple firmware; substitutes named |
| Device services | One peripheral at a time, dependencies listed | Driver source and firmware permissions known; measurable test defined |
| Apple component study | API/ABI/private dependency map | No redistribution of proprietary binaries; signing boundary documented |

## Status language

Use “builds” for compilation, “boots” for reaching a stated execution point, “runs userspace” for a named environment, and “works” only for enumerated tests. Qualify every statement with device/revision and source commit. The [matrix](COMPATIBILITY-MATRIX.md) is the canonical summary; detailed procedures belong under `research/`.
