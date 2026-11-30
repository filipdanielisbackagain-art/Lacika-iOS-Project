# XNU kernel

## Public architecture

Apple describes XNU as a hybrid kernel combining Mach, BSD components, and IOKit. Public source is organized around `osfmk/` (Mach and kernel foundations), `bsd/`, `iokit/`, `libkern/`, `pexpert/`, and related support code. Apple publishes ARM64 source, but that fact does not establish support for a particular ARM64 board or SoC.

Mach contributes tasks, threads, virtual memory, IPC, and scheduling facilities. BSD contributes process and credential structures, POSIX system calls, VFS, sockets, and networking. IOKit supplies a C++ device/driver model and matching lifecycle/power abstractions. XNU's memory management, process management, locking, interrupt paths, and initialization are tightly integrated with platform code and drivers.

## ARM64 and platform bring-up

The kernel needs a correct entry state, exception-level transition, cache/TLB state, page tables, memory map, interrupt-controller setup, timer, SMP bring-up, console/debug route, and platform-specific device discovery. The relevant configuration, machine-dependent code, and drivers must agree with the board. A generic ARM64 compilation only establishes that a compiler produced instructions for an ISA family.

## Why compilation is not compatibility

Successful compilation does not supply Motorola boot protocol support, Qualcomm register maps, clocks, power domains, interrupt routing, IOMMU mappings, device firmware, or drivers. It does not resolve Apple platform assumptions (device tree conventions, Apple SoC peripherals, Apple-specific boot arguments, security coprocessors, or userspace ABI). Nor does it make signed iOS services trust an unrecognized device. Each of these requires a separate source-level analysis and, eventually, test evidence.

## What is and is not public

The XNU source repository is primary evidence for the released source. It is not the complete source for iOS 26, all Apple drivers, firmware, secure boot keys, or every private interface. Release tags and platform configuration should be pinned for any future build analysis; `main` is a moving target.

## References

- [Apple XNU source and architecture summary](https://github.com/apple-oss-distributions/xnu)
- [Apple XNU ARM64 startup source](https://github.com/apple-oss-distributions/xnu/tree/main/osfmk/arm64)
- [Apple Public Source License](https://www.apple.com/legal/sla/docs/ApplePublicSourceLicense2.0.pdf)
- [HakiOS XNU-derived kernel port (upstream, not Lacika)](https://github.com/oosexgang/hakios-xnu-kernel)
