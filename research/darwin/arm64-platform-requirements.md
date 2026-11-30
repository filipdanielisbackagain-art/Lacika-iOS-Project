# ARM64 Platform Requirements for XNU Research

## Core distinction

ARM64 is an instruction-set architecture. It does not define one universal smartphone boot protocol, memory map, interrupt-controller configuration, firmware interface, or peripheral layout.

An ARM64-capable CPU is therefore a necessary compatibility clue for an ARM64 kernel, not proof that a particular board can boot that kernel.

Apple's public XNU repository includes ARM64 support. That fact does not establish generic support for all ARM64 SoCs or for the Moto G60.

## Platform facilities a kernel needs

A practical kernel port must establish and validate at least the following areas. Exact implementation requirements depend on the target XNU revision and platform design.

| Area | Why it matters | Moto G60 status in this project |
|---|---|---|
| Entry and boot handoff | Kernel needs a defined entry state, arguments, and firmware-to-kernel contract. | Unknown |
| Exception level and CPU state | Kernel must enter with supported processor state and exception configuration. | Unknown |
| Physical memory map | Kernel needs trustworthy RAM ranges and reserved regions. | Unknown; device audit and boot artifacts needed |
| MMU and page tables | Kernel must establish or adopt valid address translation and memory attributes. | Unknown |
| Interrupt controller | Timely interrupt delivery is required for devices and scheduling. | Unknown |
| Architectural timers | Scheduler and timekeeping need reliable timer sources. | Unknown |
| SMP startup | Additional CPU cores need a supported startup and coordination path. | Unknown |
| Device description | Kernel must discover hardware resources and topology through an agreed mechanism. | Unknown |
| Console/debug path | Early diagnostics are essential to diagnose failures before user space. | Unknown |
| Storage and root filesystem | Kernel must access a supported storage controller and mount a compatible root. | Unknown |
| Power, clocks, and reset | Many devices require platform-specific sequencing and power management. | Unknown |

## Generic ARM64 mechanisms versus platform work

The architecture provides standard mechanisms such as exception levels, translation regimes, and architectural timer facilities. A board still determines how firmware configures them, which interrupt controller is present, how memory is reserved, how secondary CPUs start, and how peripherals are wired.

A port must not substitute guessed register addresses or assumed device-tree values for verified evidence.

## Boot contract questions

Before attempting any kernel image:

- What exact bootloader and firmware handoff does XT2135-2 use?
- Which image format and header version does the stock boot chain accept?
- What registers and exception level are expected at kernel entry?
- Is a device tree, ACPI table, or another hardware description passed?
- Which memory regions are reserved for firmware, modem, secure-world components, and peripherals?
- How are initramfs, command line, and boot configuration supplied?
- What verified-boot and signature checks apply?

These questions require exact-variant evidence. Do not infer the answers from another Motorola model.

## Safe research sequence

1. Collect read-only ADB properties and kernel information.
2. Identify exact stock firmware/build and matching device-tree/kernel sources.
3. Preserve hashes of any legally obtained stock artifacts.
4. Inspect image metadata offline; do not flash modified images.
5. Map the stock boot chain and handoff from reliable source evidence.
6. Compare platform requirements with the selected XNU revision.
7. Only then design a controlled, reversible experiment using a separate test device or recovery plan.

## References

- [Apple XNU source](https://github.com/apple-oss-distributions/xnu)
- [Arm Architecture documentation](https://developer.arm.com/documentation/)
- [Arm Architecture Reference Manual resources](https://developer.arm.com/Architectures/Arm%20Architecture)
- [Linux ARM64 boot protocol documentation](https://docs.kernel.org/arch/arm64/booting.html) — useful as a comparison for Linux, not evidence of XNU's boot protocol.
