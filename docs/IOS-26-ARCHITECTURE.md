# iOS 26 architecture: public view and limits

## What can be said from public sources

iOS is Apple's operating system for Apple mobile hardware. Apple's public Darwin and XNU source releases expose important foundations, including the Mach/BSD hybrid kernel and selected libraries and tools. Apple's platform security guide describes device-specific secure boot, code-signing, data protection, and hardware security services. Public SDK documentation describes supported interfaces such as Core Foundation, Core Graphics, UIKit, and Metal for their intended Apple platforms.

That is not a complete iOS source release. The installed operating system also depends on private or restricted services, platform-specific frameworks, firmware, entitlements, signing, and Apple-designed hardware. Public XNU source does not by itself provide a complete buildable iOS image or a generic ARM64 board-support package.

## High-level dependency picture

```text
Applications and Apple frameworks (UIKit, CoreGraphics, CoreFoundation, Metal APIs)
                    ↓
System services and daemons (including launchd-managed services)
                    ↓
Darwin libraries, POSIX/BSD interfaces, platform services
                    ↓
XNU: Mach + BSD + IOKit + platform-specific code
                    ↓
Apple boot chain, signed firmware, SoC/security hardware and device drivers
```

The diagram is conceptual. Real dependencies cross these boundaries and vary by OS build and device.

## Framework and service dependencies

- **CoreFoundation:** foundational data, collections, run loops, and runtime services; public source exists for some releases, but not every platform detail is open.
- **CoreGraphics / Quartz:** graphics and display abstractions with platform backends and private implementation pieces.
- **UIKit / SpringBoard:** iOS user-interface and home-screen stack. UIKit's public SDK API is not a portable operating-system layer; SpringBoard is an Apple system app, not a public open-source desktop shell.
- **Metal:** API plus Apple GPU/compiler/runtime stack. Adreno hardware cannot execute Apple's GPU stack by virtue of implementing a graphics API; a distinct driver and shader/compiler path would be needed.
- **launchd:** service manager and init system integrated with Darwin-specific service definitions and launch semantics.
- **Security services:** code signing, AMFI, keybags, Secure Enclave, SEP firmware, trust caches, and platform policy are coupled to Apple hardware and signed system software.

## iOS 26 binaries and architecture

An ARM64 CPU family match is necessary for many native binaries but is not sufficient. Compatibility also depends on ABI, arm64 versus arm64e features, system call behavior, dyld/loader support, framework versions, entitlements, code signing, kernel interfaces, and hardware services. The Moto G60's Qualcomm ARMv8-A implementation and Adreno GPU are not an Apple iPhone platform identity. This project has not inspected or run iOS 26 binaries on XT2135-2.

## HakiOS as current context

The [HakiOS repository](https://github.com/oosexgang/hakios-xnu-kernel) currently describes an XNU/Darwin port with its own loader, device drivers, and stand-ins for closed Apple components. Its README reports Darwin 26/27 experiments on other devices and QEMU. This shows why research should distinguish an adapted system assembled from open XNU plus compatibility substitutes from an unmodified Apple iOS release. Those reports are not Lacika tests, are not for the Moto G60, and should be rechecked against their exact source revision before relying on details.

## References

- [Apple Open Source](https://opensource.apple.com/)
- [Apple XNU source](https://github.com/apple-oss-distributions/xnu)
- [Apple Platform Security](https://support.apple.com/guide/security/welcome/web)
- [Apple Developer documentation](https://developer.apple.com/documentation/)
- [HakiOS source and status](https://github.com/oosexgang/hakios-xnu-kernel)
- [HakiOS reported Darwin boot status](https://github.com/oosexgang/hakios-xnu-kernel/blob/main/docs/darwin26-boot.md)
