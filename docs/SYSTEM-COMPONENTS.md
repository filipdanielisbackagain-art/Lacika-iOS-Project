# System component research

| Component | Public status | Main dependency / obstacle on XT2135-2 |
|---|---|---|
| Darwin userspace | Parts are published; the complete iOS userspace is not | ABI, loader, libraries, services, policy, firmware, and platform assumptions |
| XNU | Source is published under APSL terms | Board support, drivers, boot handoff, build configuration, and security integration |
| launchd | Darwin component with public-source material | Requires Darwin service model, launch configuration, dependencies, and policy |
| IOKit | Public framework/kernel source portions | Drivers need to be written/adapted for exact Moto hardware; private drivers absent |
| CoreFoundation | Public-source portions and API docs | Exact release/build and platform behavior can differ; not all internals available |
| CoreGraphics | Public API documentation; implementation not fully open | Display/GPU backend and private system integrations |
| Metal | Public API/specification documentation | Apple's runtime/compiler and Apple GPU assumptions; Adreno requires separate backend work |
| SpringBoard | Proprietary Apple system application | Entitlements, private APIs, Apple services, code signing, system frameworks |
| UIKit | Public SDK API; implementation/platform stack proprietary | iOS runtime, private dependencies, signing and device services |
| Apple security services | Architecture described publicly, implementations partly closed | Secure Enclave/SEP, keybags, trusted boot, device personalization, signatures, entitlements |

“Public source” does not mean freely interchangeable binaries, complete platform source, or license to redistribute. Apple's SDK/API documentation describes supported development interfaces; it does not provide a portable iOS image. User-supplied firmware is outside this repository and must not be uploaded here.

HakiOS reports stand-ins for closed components in its own port. If Lacika studies that work, it must identify each substitute explicitly and must not describe it as Apple's original closed service.

## References

- [Apple Open Source releases](https://opensource.apple.com/releases/)
- [Apple XNU](https://github.com/apple-oss-distributions/xnu)
- [Apple Developer documentation](https://developer.apple.com/documentation/)
- [Apple Platform Security](https://support.apple.com/guide/security/welcome/web)
- [Apple Public Source License](https://www.apple.com/legal/sla/docs/ApplePublicSourceLicense2.0.pdf)
- [HakiOS kernel and port description](https://github.com/oosexgang/hakios-xnu-kernel)
