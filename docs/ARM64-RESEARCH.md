# ARM64 research notes

## Instruction-set compatibility

“ARM64” commonly means AArch64 execution state in the Arm A-profile architecture. It identifies an instruction-set/architectural family. It does not guarantee identical optional extensions, exception configuration, memory map, firmware interface, interrupt controller, timers, cache topology, or peripheral access. Exact CPU feature registers must be read on the target before selecting kernel paths.

## Exception levels and initial state

An ARMv8-A system can use exception levels EL0–EL3 for applications, operating systems, hypervisor, and secure monitor roles, but the implemented and enabled levels are platform-specific. A kernel entry needs documented state: current EL, stack, MMU/cache state, exception vectors, coherency, and boot arguments. Apple and Qualcomm boot chains may enter an OS with different state and handoff data.

## MMU, memory, interrupts

The port must map RAM and MMIO with correct attributes, reserve secure/vendor regions, establish translation tables, manage TLB/cache coherency, and discover memory reliably. Interrupt-controller generation, distributor/redistributor layout, per-CPU interfaces, interrupt IDs, timers, and trigger types must be taken from the exact board description. Device tree is a hardware description format, not executable driver support. The stock DTB is a high-value starting point, but it must be captured from the exact variant and interpreted with binding/source documentation.

## CPU initialization and SMP

Secondary CPU release, PSCI or another firmware call convention, power states, cache coherency, timer setup, affinity IDs, and firmware-owned resources are platform contracts. Apple’s SoCs and Qualcomm’s SM7150-AC platform need not use the same initialization path. Guessing register addresses or copying one sibling device’s tree is unsafe and unreliable.

## Requirements for a future audit

Capture on XT2135-2: CPU implementer/part and feature registers, boot log, stock DTB, memory/reserved-memory nodes, chosen/stdout properties, interrupt controller and timer nodes, PSCI method, firmware interface, and bootloader handoff. Record source build and hashes while excluding proprietary firmware from Git. Compare against a pinned XNU source revision and documented target configuration.

## References

- [Arm Architecture Reference Manual (Arm developer documentation)](https://developer.arm.com/documentation/ddi0487/latest)
- [Apple XNU ARM64 source](https://github.com/apple-oss-distributions/xnu/tree/main/osfmk/arm64)
- [Android device tree and boot DTB overview](https://source.android.com/docs/core/architecture/bootloader/dtb-images)
- [Android boot image header](https://source.android.com/docs/core/architecture/bootloader/boot-image-header)
- [HakiOS current device/SoC source, an example of device-specific work](https://github.com/oosexgang/hakios-sm7325)
