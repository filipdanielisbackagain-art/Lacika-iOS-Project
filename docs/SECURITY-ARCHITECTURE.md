# Security architecture

## Apple platform model

Apple documents a secure boot chain rooted in immutable Boot ROM on its devices. Boot components verify the next stage, including the OS kernel; device security also uses hardware security facilities and, on iPhone, the Secure Enclave and SEP software. Code signing, system software authorization, sandboxing, data protection, and entitlement policy are part of the platform design. Apple's chain is rooted in Apple hardware and Apple-controlled signing material; a Moto G60 cannot be presumed to satisfy it.

## Motorola/Qualcomm model

The Moto G60 uses a Qualcomm platform with Motorola's bootloader and Android Verified Boot / device-specific signing arrangements. Exact policy for XT2135-2, unlock eligibility, rollback behavior, and temporary boot support must be confirmed for the device and region. Snapdragon 732G's advertised security features are SoC-level capabilities; they do not establish the phone's configured trust chain or availability of Apple-compatible security functions.

## Practical implications

Apple-signed iOS components may reject an unknown hardware identity, boot chain, entitlement, or absent secure service. Bypassing or replacing parts changes the security properties and may make the result a research adaptation rather than a stock iOS platform. Apple security services such as SEP/keybags have no known drop-in equivalent on this device. This is a major feasibility barrier, even if a modified XNU kernel can run.

## Research boundaries

Do not store credentials, keys, proprietary firmware, or personal identifiers in Git. Do not attempt to bypass activation, access controls, or signing protections. The project can study public specifications and source, document boot-state behavior, and test open code through lawful, controlled methods. Any future security experiment requires a specific threat model and recovery plan.

## References

- [Apple: iPhone and iPad boot process](https://support.apple.com/guide/security/boot-process-for-iphone-and-ipad-devices-secb3000f149/web)
- [Apple Platform Security guide](https://support.apple.com/guide/security/welcome/web)
- [Apple: secure software updates](https://support.apple.com/guide/security/secure-software-updates-secf683e0b36/web)
- [Qualcomm Snapdragon 732G security features](https://www.qualcomm.com/smartphones/products/7-series/snapdragon-732g-mobile-platform)
- [Android Verified Boot overview](https://source.android.com/docs/security/features/verifiedboot)
