# Darwin architecture

Darwin is Apple's Unix-based operating-system foundation used by macOS and iOS-family systems. The publicly visible stack includes XNU, BSD/POSIX interfaces, libraries such as libSystem, and parts of the userland. Darwin is not synonymous with the complete iOS product: commercial platform frameworks, services, drivers, firmware, and system applications may be proprietary or device-specific.

## Kernel/user boundary

Processes use system calls and Mach interfaces to request kernel services. BSD provides Unix process, credential, filesystem, networking, and syscall facilities; Mach provides tasks, threads, virtual memory, IPC/message ports, and scheduling primitives. XNU integrates the subsystems rather than behaving as a pure academic microkernel with all services isolated in userspace. IOKit provides a C++ driver framework, although modern Apple driver models and device-specific implementations are not all available as portable code.

## Userspace

`launchd` participates in early userspace startup and manages services. System libraries, frameworks, daemons, launch configuration, entitlements, code-signing policy, and private APIs form a versioned environment. Reusing one Darwin binary on another Darwin build can fail because of ABI/API and private dependency changes. iOS has additional platform policy, sandboxing, signing, and hardware service dependencies.

## Porting implications

Porting Darwin means more than compiling a set of POSIX programs. A target needs a kernel/platform interface, usable filesystems, loader/runtime, service management, security policy, and all hardware services required by the chosen userspace. A port might implement compatible replacements or narrow test environments, but these must be called out rather than represented as Apple's original components.

## References

- [Apple XNU source overview](https://github.com/apple-oss-distributions/xnu)
- [Apple Open Source releases](https://opensource.apple.com/releases/)
- [Apple Open Source releases](https://opensource.apple.com/releases/)
- [HakiOS architecture guide (upstream project description)](https://github.com/oosexgang/hakios-xnu-kernel/blob/main/docs/concepts/architecture.md)
