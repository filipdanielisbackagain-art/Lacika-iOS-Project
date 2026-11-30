# Architecture overview

Lacika investigates layers independently. The diagram shows dependencies to examine, not an implementation that currently exists.

```text
┌────────────────────────────────────────────────────┐
│ iOS 26 apps / UIKit / SpringBoard (Apple components)│
├────────────────────────────────────────────────────┤
│ Darwin services, launchd, libraries, runtime        │
├────────────────────────────────────────────────────┤
│ XNU (Mach + BSD + IOKit) / selected replacements   │
├────────────────────────────────────────────────────┤
│ Target board support: boot handoff, DTB, drivers    │
├────────────────────────────────────────────────────┤
│ Motorola boot stages + Qualcomm Snapdragon 732G     │
└────────────────────────────────────────────────────┘
```

The upper box is a research target, not a promise. Depending on licensing and availability, a future experiment may use an open XNU/Darwin-derived subset with clearly labeled substitutes. An adapted system must not be called stock iOS.

## Boundaries

1. **Boot/firmware:** Motorola and Qualcomm chain, image format, trust policy, device tree, firmware handoff.
2. **Kernel:** XNU source revision, ARM64 setup, Mach/BSD facilities, IOKit drivers, security hooks.
3. **Userspace:** loader, filesystem, launchd, libraries, service definitions and ABI.
4. **Apple frameworks/apps:** public API surface versus proprietary implementation/private services.
5. **Peripherals/security:** display, GPU, radio, audio, camera, storage, sensors, TEE/SEP/key services.

Every boundary needs independent evidence and tests. A result in one layer does not imply the next layer works. See [system design](SYSTEM-DESIGN.md) and [compatibility matrix](COMPATIBILITY-MATRIX.md).
