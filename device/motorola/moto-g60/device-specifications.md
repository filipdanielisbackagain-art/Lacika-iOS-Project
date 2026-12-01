# Device specifications

| Field | Current value | Confidence / note |
|---|---|---|
| Manufacturer | Motorola Mobility | Motorola declaration |
| Product/model | moto g60 / moto g60 vision | Motorola labels XT2135-2 as moto g60; UK support database calls it g60 vision |
| Model number | XT2135-2 | Manufacturer declaration |
| Device codename | `hanoip` | Community Android target/device-tree sources; confirm against exact software build |
| SoC | Qualcomm Snapdragon 732G, SM7150-AC | Qualcomm product brief identifies part and family features; actual unit not inspected |
| CPU | Qualcomm Kryo 470, 64-bit, up to 2.3 GHz | SoC-level specification; exact feature registers not captured |
| GPU | Qualcomm Adreno 618 | SoC-level specification; no driver or Metal capability inferred |
| Original OS | Android 11 | Product launch documents/market records; exact unit may have a later build |
| Later OS | Android 12 update available/documented | Motorola Moto G60 Android 12 guide; region and channel matter |
| WLAN / Bluetooth | Motorola declares WLAN and BT 5.0 for XT2135-2 | Module, bus, firmware, and negotiated modes unknown |
| Cellular | Motorola declaration lists GSM/UMTS/LTE bands | Exact RF front-end/active bands vary by region and carrier |
| Display, touch, RAM, storage, sensors, cameras, audio | Not confirmed in this project | Collect exact SKU and stock DTB/source; no values guessed |

## Notes on specifications

Qualcomm product briefs describe capabilities of the platform family, not necessarily every feature implemented, enabled, or licensed in one phone. Product listing sites may combine sibling SKU specifications; do not treat them as primary evidence for this exact unit. The user-provided value “Original operating system: Android 12” is corrected here: Android 12 is documented as a Moto G60 upgrade; launch OS is Android 11.


## User-provided read-only ADB observations

**Evidence source:** values supplied by the owner as results collected directly from the Moto G60 using ADB. The project did not re-run the capture. Capture timestamp, raw output, build fingerprint, and exact ADB model value were not supplied.

| ADB observation | Reported value | Scope |
|---|---|---|
| Device codename | `hanoip` | Device-reported |
| `ro.product.vendor.device` | `hanoip` | Device-reported |
| Hardware / `ro.boot.hardware` | `qcom` | Device-reported |
| Board platform | `sm6150` | Device-reported |
| SoC model | `SM7150` | Device-reported; property key was not included in the supplied notes |
| SoC manufacturer | `QTI` | Device-reported; property key was not included in the supplied notes |
| Bootloader version | `MBM-3.0-hanoip_retail-9522caba9cf-231027` | Device-reported |
| Boot device | `1d84000.ufshc` | Device-reported |
| Verified Boot state | `green` | Device-reported state only |
| `ro.boot.flash.locked` | `1` | Android reports the bootloader as locked |
| Android version / SDK | `12` / `31` | Device-reported |
| `ro.boot.slot_suffix` | No visible value | Slot arrangement/current slot remain unknown |

The ADB `sm6150` board-platform value, ADB `SM7150` SoC-model value, and existing Qualcomm product-specification claim `SM7150-AC` are kept separate. Their relationship is unresolved; no explanation is inferred. One SDK attempt used an extra `_b` and returned no result; the corrected `ro.build.version.sdk` returned `31`. An earlier `/proc/cpuinfo` attempt failed with a shell syntax error and is not evidence.

These observations supplement but do not replace the manufacturer and Qualcomm references below. They do not prove an exact regional SKU, partition map, bootloader Fastboot state, XNU support, or driver operation.


## Sources

- [Motorola XT2135-2 Declaration of Conformity](https://en-us.support.motorola.com/ci/fattach/get/79315385/1664922506/redirect/1/filename/XT2135-2_Moto%2BG60%2BVision%2BMC38C%2BRED%2BDoC.pdf)
- [Qualcomm Snapdragon 732G product page](https://www.qualcomm.com/smartphones/products/7-series/snapdragon-732g-mobile-platform)
- [Qualcomm product brief PDF](https://www.qualcomm.com/content/dam/qcomm-martech/dm-assets/documents/qualcomm-snapdragon-732g-mobile-platform-product-brief.pdf)
- [Motorola Moto G60 Android 12 user guide](https://help.motorola.com/hc/3260/12/pdf/help-moto-g60-12-global-en-us.pdf)
- [Motorola Moto G60 Android 11 user guide](https://help.motorola.com/hc/3260/11/pdf/help-moto-g60-11-global-en-us.pdf)
- [Community Android target index identifying `hanoip`](https://github.com/moto-common/android_device_motorola_targets)
- [Android device tree source](https://github.com/motorola-sm6150-devs/device_motorola_hanoip)
