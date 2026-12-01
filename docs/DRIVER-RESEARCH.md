# Driver research

## Driver model mismatch

Android's Linux kernel uses Linux device drivers, device-tree bindings, Qualcomm downstream/vendor interfaces, and proprietary firmware. XNU provides IOKit and platform-driver mechanisms. A Linux driver cannot be loaded into XNU as-is; a new driver or carefully scoped compatibility implementation must match XNU interfaces and the target OS revision.

## Subsystem questions

- **Display:** Identify panel, DSI controller, bridge, clocks, reset sequence, framebuffer handoff, and backlight. Is a basic framebuffer passed by boot firmware? Is modesetting possible without the vendor stack?
- **Touch:** Identify controller, bus/address, firmware, interrupts, calibration, and multitouch protocol.
- **GPU:** Determine Adreno 618 GPU generation/revision, GMU/firmware dependencies, IOMMU mappings, memory heaps, command submission, and compiler/runtime. Metal on Adreno needs a substantial backend and API translation/driver work; OpenGL/Vulkan availability alone is insufficient.
- **Wi-Fi/Bluetooth:** Identify combo chip/module, transport, calibration/NVRAM, firmware, regulatory database, and coexistence path. XT2135-2's declaration lists Wi-Fi and BT 5.0 but not the exact part.
- **Audio:** Identify codec, DSP, amplifier, routing, firmware, clocks, and mixer controls.
- **Camera:** Identify all sensors, EEPROM/calibration, ISP/DSP pipeline, actuators, and vendor firmware. The Qualcomm ISP feature list does not identify the Moto G60 sensor stack.
- **USB/storage:** Identify controller mode, PHY, UFS/eMMC part and protocol version, partition layout, DMA/IOMMU behavior, and recovery/debug access.
- **Sensors/radios:** Identify devices, buses, interrupt/wakeup behavior, firmware and calibration. Cellular modem functionality is not implied by CPU compatibility.

## Evidence sources

Use exact-branch Motorola kernel and device-tree sources when available, matching Android build fingerprints and SKU. Qualcomm product briefs describe capabilities, not board wiring. HakiOS's separate SM7325 device repository is a useful example of device-specific files and firmware boundaries, but it targets POCO X5 Pro / SM7325, not Moto G60 / SM7150-AC.

## References

- [Apple XNU IOKit source](https://github.com/apple-oss-distributions/xnu/tree/main/iokit)
- [Motorola kernel-msm source](https://github.com/MotorolaMobilityLLC/kernel-msm)
- [Motorola kernel WLAN/device-tree repositories](https://github.com/MotorolaMobilityLLC)
- [Qualcomm Snapdragon 732G product brief](https://www.qualcomm.com/content/dam/qcomm-martech/dm-assets/documents/qualcomm-snapdragon-732g-mobile-platform-product-brief.pdf)
- [HakiOS SM7325 device repository (different SoC/device)](https://github.com/oosexgang/hakios-sm7325)

## Device audit evidence boundary

User-provided ADB results report `qcom` hardware, board platform `sm6150`, SoC model `SM7150`, SoC manufacturer `QTI`, and boot device `1d84000.ufshc`. They do not identify the display, touch, GPU revision, Wi-Fi/BT module, audio codec, camera sensors, sensor hub, storage part, bus addresses, IRQs, or usable XNU drivers. The board-platform/SoC-model difference and the existing `SM7150-AC` product claim remain unresolved. No experimental driver has been tested on this physical hardware.

