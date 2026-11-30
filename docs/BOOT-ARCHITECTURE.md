# Boot architecture

## Two different boot environments

An iPhone starts from Apple SoC Boot ROM and a chain of Apple-signed boot components. Apple documents that each step verifies the next, including the kernel, and that secure boot is coupled to Apple hardware roots of trust. A Motorola phone has a Motorola/Qualcomm boot chain and Android-oriented image/partition contracts. Apple's iBoot chain cannot be assumed to run on Motorola silicon, and an iPhone kernel image is not automatically a valid Android boot image.

Android boot images carry a versioned header and can include a kernel, ramdisk, DTB, and related metadata; exact partitions and bootloader behavior vary by Android release and device. A device tree supplies hardware description data; it does not initialize all hardware by itself.

## What is known about XT2135-2

The exact variant is identified in Motorola's Declaration of Conformity as moto g60 XT2135-2. A Motorola G60 Android 12 user guide exists, and public Motorola kernel-source repositories/issues point to the S2RIS32 Android 12 release family. These sources do not establish this device's current bootloader unlock state, fastboot boot support, AVB configuration, partition map, image header version, rollback indexes, or whether an alternative kernel can be accepted.

## Handoff requirements to investigate

Before any kernel experiment, characterize: boot stages and version, verified-boot state, unlock policy and exact SKU eligibility, active slot scheme, boot/vendor_boot/init_boot/recovery layout, image header and page size, kernel compression, DTB placement, reserved memory, command line/bootconfig, initramfs handoff, PSCI/SMP interface, and display/serial console availability. Save hashes and documentation; do not commit vendor images.

## Safe research sequence

1. Read official Motorola unlock/recovery documentation for the exact SKU and region.
2. Inspect stock properties, partition metadata, DTB, and boot logs using non-destructive read-only methods.
3. Verify that a complete stock restore package and recovery route exist before changing boot state.
4. If an experiment is later approved, prefer a documented temporary boot mechanism where the exact device supports it; never infer support from another model.
5. Record what the bootloader accepted and what executed. “Fastboot accepted a payload,” “kernel reached early console,” and “userspace started” are distinct milestones.

No boot image has been built or tested by this project. The repository intentionally includes no synthetic or purported flash image.

## References

- [Apple: iPhone and iPad boot process](https://support.apple.com/guide/security/boot-process-for-iphone-and-ipad-devices-secb3000f149/web)
- [Apple: system security overview](https://support.apple.com/guide/security/welcome/web)
- [Android boot image header](https://source.android.com/docs/core/architecture/bootloader/boot-image-header)
- [Android DTB images](https://source.android.com/docs/core/architecture/bootloader/dtb-images)
- [Motorola XT2135-2 Declaration of Conformity](https://en-us.support.motorola.com/ci/fattach/get/79315385/1664922506/redirect/1/filename/XT2135-2_Moto%2BG60%2BVision%2BMC38C%2BRED%2BDoC.pdf)
- [Motorola kernel source organization](https://github.com/MotorolaMobilityLLC/kernel-msm)
