---
summary: "Indoor Cudy LT700 R32 OpenWrt support assessment, stock-firmware forensics, unsafe image findings, and safe port-development plan."
status: in-progress
tags: [devices, network, openwrt, firmware, cudy]
private: false
---

## Purpose

Record OpenWrt research for the indoor Cudy LT700, distinguish it from the incompatible LT700 Outdoor, preserve firmware-analysis findings, and define a safe path toward an upstream-quality device port.

## Identity

- Research date: `2026-09-02`
- Device discussed: indoor Cudy LT700
- Observed identifying features: two nano-SIM slots and four detachable cellular antennas
- Exact sticker revision and region: not yet recorded
- Stock firmware board family: `R32`
- OpenWrt target family: `ramips/mt7621`

The two SIM slots and four detachable antennas identify the indoor model. Version `1.0` alone is ambiguous because both indoor and outdoor products have a `1.0` revision; the outdoor sticker explicitly says `LT700 Outdoor`.

## Variant Identification

| Feature | Indoor LT700 1.0/2.0 | LT700 Outdoor 1.0 |
| --- | --- | --- |
| Sticker | `LT700 1.0` or `LT700 2.0` | `LT700 Outdoor 1.0` |
| Nano-SIM slots | 2 | 1 |
| Detachable cellular antennas | 4 | 2 |
| Ethernet | 3 LAN plus 1 WAN/LAN | 1 Gigabit PoE port |
| Power | 12 VDC barrel input | 48-57 V passive PoE |
| Enclosure | Desktop | Sealed IP65 wall/pole unit |

Installation location does not identify the model. An Outdoor unit may be used indoors; sticker text and hardware layout are authoritative.

## Current OpenWrt Status

- No indoor LT700 device profile or firmware image was found in current OpenWrt snapshots.
- Indoor LT700 was absent from Cudy's OpenWrt-compatible product collection when checked.
- No upstream OpenWrt pull request for indoor LT700 was found.
- LT700 Outdoor v1 has an open, unmerged upstream pull request: OpenWrt PR `#24689`.
- Outdoor PR status at research time: open, non-draft, merge blocked, CI successful.
- Unsupported means no ready-to-flash image. It does not mean an indoor LT700 port is technically impossible.

## Stock Firmware Analysis

Both Cudy LT700 1.0 and 2.0 download pages linked the same current stock firmware during research:

- Archive: `LT700-R32-2.4.21-20250922-170147-flash.zip`
- Archive size: approximately `11.70 MiB`
- Archive SHA-256: `20dfdf750c4b8531932fee3d2ed32f9268e12afcb442d6bb19c229c8f8f72b7b`
- Contained image: `LT700-R32-2.4.21-20250922-170147-flash.bin`
- Image size: `12,648,603` bytes
- Image SHA-256: `20822fb77ba917bc300249810c3b43650386e3e2050ee3de3365fb42c7e6e849`

Cudy publishes a shared MT7628/MT7621 GPL source archive. It was identified but not downloaded or analyzed during this session. No R32 recovery image was found on the current LT700 download pages; one should be requested from Cudy before port work.

`binwalk` and device-tree decompilation produced these findings:

- Vendor base: `LEDE 17.01.5`
- Vendor revision: `2.4.21`
- Architecture: `mipsel_24kc`
- Kernel: Linux `4.4.140`
- Kernel image name: `R32`
- Device-tree model: `R32`
- Device-tree compatible strings: `OEM,MT7621`, `mediatek,mt7621-soc`
- uImage starts at image offset `0x50000`.
- uImage compressed payload size: `3,021,464` bytes.
- SquashFS starts at image offset `0x331ad8`.
- SquashFS image size: `9,187,776` bytes.
- Build timestamp: `2025-09-22`

Stock firmware being LEDE-derived does not make arbitrary OpenWrt images compatible. Device tree, flash layout, board data, image validation, and initial-install mechanism still must match.

## R32 Hardware Findings

- SoC: MediaTek MT7621, dual-core 880 MHz class
- RAM: 128 MiB
- Flash: 16 MiB SPI NOR
- Ethernet: four physical Gigabit ports
- Vendor switch map: switch port 0 WAN; ports 1-3 LAN; CPU links on ports 5 and 6
- Vendor network interfaces: `eth0` LAN and `eth1` WAN
- USB xHCI: enabled in stock device tree
- 2.4 GHz Wi-Fi files identify MT7603E-family hardware.
- 5 GHz Wi-Fi files identify MT7663E-family hardware.
- Stock image includes USB serial, QMI WWAN, CDC-NCM, RNDIS, and modem-management components.
- Stock device tree exports a modem-power control named `4g` and defines six LEDs plus reset and WPS buttons.
- Exact installed cellular modem model and USB product ID cannot be established from generic stock firmware; capture runtime `lsusb` and boot logs from the physical unit.

MT7603 and MT7663 support exists in OpenWrt's `mt76` driver family. Calibration-data offsets still need validation against the device's `factory` partition before radio testing.

## Flash Layout

Extracted stock R32 device tree defines this 16 MiB layout:

| Partition | Start | Size | End | Notes |
| --- | --- | --- | --- | --- |
| `u-boot` | `0x000000` | `0x030000` | `0x030000` | Bootloader |
| `u-boot-env` | `0x030000` | `0x010000` | `0x040000` | Boot environment |
| `factory` | `0x040000` | `0x010000` | `0x050000` | MAC/radio calibration data |
| `firmware` | `0x050000` | `0xf80000` | `0xfd0000` | Kernel and root filesystem |
| `debug` | `0xfd0000` | `0x010000` | `0xfe0000` | Vendor data |
| `backup` | `0xfe0000` | `0x010000` | `0xff0000` | Vendor backup data |
| `bdinfo` | `0xff0000` | `0x010000` | `0x1000000` | Model, identity, and board data |

Any LT700 image must end its firmware partition at `0xfd0000`. `factory`, `debug`, `backup`, and `bdinfo` require backups and must not be included in writable firmware/overlay space.

## Outdoor Intermediate Firmware

User-supplied Google Drive archive:

- Archive name: `LT700 Outdoor V1.0.zip`
- Archive SHA-256: `886003c2b70b51c28c0df595e7a9f45f891471725ae33f4d77135cd6ca95d952`
- Contained image: `openwrt-ramips-mt7621-cudy_lt700-outdoor-v1-squashfs-flash.bin`
- Contained image size: `7,537,504` bytes
- Contained image SHA-256: `5fd23664c398a387809957be957291aafe8c5875fda44f40e54863d2f142bcd3`

OpenWrt PR `#24689` describes this as an RSA-signed intermediate image supplied by Cudy. The PR's intended migration is OEM web upload, boot OpenWrt at `192.168.1.1`, then install the matching regular sysupgrade image.

This image targets LT700 Outdoor v1 board `R43`, not indoor board `R32`. Never flash it to an indoor LT700. Filename, enclosure, port count, and board layout all differ. The archive's hashes above identify analyzed bytes; no separate authoritative checksum was published to independently authenticate them.

## Unsafe Unofficial Build

Repository `andiwand250380-hash/cudy-lt700-openwrt` was inspected because it claims LT700 v1 support. It is not a validated LT700 port:

- Repository created `2026-08-25` with no release artifacts or upstream review when checked.
- Branch `firmware/cudy-lt700-v1.0` adds build configuration and documentation but no LT700 device tree or target definition.
- Build config merely selects upstream profile `CONFIG_TARGET_ramips_mt7621_DEVICE_adslr_g7=y`.
- ADSLr G7 defines five Ethernet ports, unlike indoor LT700's four.
- ADSLr G7 defines firmware from `0x50000` through end of flash with size `0xfb0000`.
- R32 firmware must stop at `0xfd0000`, preserving final `0x30000` for `debug`, `backup`, and `bdinfo`.

Using that profile could let writable firmware/overlay space consume LT700 vendor partitions and destroy board identity or calibration data. Do not flash its ADSLr G7 images.

## Port Feasibility

Indoor LT700 is a plausible OpenWrt port. Basic SoC, Ethernet, NOR, USB, and Wi-Fi components have upstream foundations. Expected uncertainty is concentrated in board-specific integration.

| Subsystem | Assessment |
| --- | --- |
| MT7621 boot/kernel | Strong upstream foundation |
| SPI NOR layout | Known from extracted stock DTB |
| Ethernet | Port map known; must translate to current DSA syntax and test |
| MT7603/MT7663 Wi-Fi | Driver support likely; calibration offsets need hardware validation |
| Cellular data | Likely standard QMI/USB path; physical modem ID needs capture |
| Dual-SIM switching | Unknown board/modem control; requires runtime and GPIO/AT-command testing |
| LEDs/buttons | GPIO definitions available from stock DTB; names/polarity require testing |
| Initial installation | Blocked by signed OEM image requirement unless Cudy assists or bootloader path is established |
| Recovery | Must be proven before any flash write |

## Safe Development Plan

1. Record exact sticker model, hardware revision, and EU/US region.
2. Save current firmware version and all relevant OEM status-page details.
3. Ask Cudy for an official R32 recovery image and instructions; none was found on the current download pages.
4. Ask Cudy for an RSA-signed OpenWrt intermediate image specifically for indoor LT700 R32 revision/region.
5. Open device and capture boot log using 3.3 V TTL UART. Connect GND, adapter RX, and adapter TX only; do not connect adapter VCC.
6. Capture runtime hardware inventory: `/proc/cpuinfo`, `/proc/mtd`, complete `dmesg`, `lsusb`, `lspci`, network interfaces, switch state, GPIO state, and modem AT identification.
7. Create at least two verified full 16 MiB flash backups. Keep private copies outside Git and compare hashes.
8. Build a dedicated current-OpenWrt R32 device tree. Preserve all stock partition boundaries and read-only board-data partitions.
9. Build an initramfs image and boot it from RAM through U-Boot/TFTP. Do not write flash during initial tests.
10. Validate Ethernet port order, both radios, calibration, LTE/QMI operation, both SIM slots, LEDs, buttons, MAC addresses, reboot, and watchdog behavior.
11. Create sysupgrade support only after repeatable RAM boots and a tested recovery route.
12. Submit device support upstream so image metadata, upgrade checks, and review protect future users.

If UART or non-destructive RAM boot is unavailable, stop. A proper 3.3 V SPI programmer and tested clip/wiring may be needed for recovery; verify voltage before attaching it.

## Required Next Evidence

- Photograph or exact transcription of bottom sticker
- Hardware version and region
- Current firmware version
- UART pad photograph and boot log
- Full flash dump hashes
- `factory` and `bdinfo` structure, kept private if they contain unique identifiers
- Actual cellular modem USB ID and `ATI` response
- U-Boot environment and available boot/recovery commands

## Sources

- [Cudy LT700 1.0 product page](https://www.cudy.com/products/lt700-1-0)
- [Cudy LT700 2.0 product page](https://www.cudy.com/products/lt700-2-0)
- [Cudy LT700 Outdoor 1.0 product page](https://www.cudy.com/products/lt700-outdoor-1-0)
- [Cudy LT700 1.0 download center](https://www.cudy.com/pages/download-center/lt700-1-0)
- [Cudy LT700 2.0 download center](https://www.cudy.com/pages/download-center/lt700-2-0)
- [Cudy R32 stock firmware analyzed here](https://www.cudy.com/cdn/shop/files/LT700-R32-2.4.21-20250922-170147-flash.zip?v=3276032468400184703)
- [Cudy shared MT7628/MT7621 GPL source archive](https://drive.google.com/file/d/1sDSWjrw51HYsv-NPoADaDgPwrUE7EtgL/view?usp=drive_link)
- [Cudy OpenWrt-compatible products](https://www.cudy.com/collections/openwrt)
- [OpenWrt LT700 Outdoor v1 PR #24689](https://github.com/openwrt/openwrt/pull/24689)
- [OpenWrt ramips/mt7621 snapshot profiles](https://downloads.openwrt.org/snapshots/targets/ramips/mt7621/profiles.json)
- [User-supplied LT700 Outdoor archive](https://drive.google.com/file/d/1u3w1LsK3sPd2raSTqnkPso5a5VTc3pzx/view?usp=drive_link)
- [Unofficial LT700 repository assessed as unsafe](https://github.com/andiwand250380-hash/cudy-lt700-openwrt)
- [Unofficial build configuration selecting ADSLr G7](https://github.com/andiwand250380-hash/cudy-lt700-openwrt/blob/firmware/cudy-lt700-v1.0/configs/cudy-lt700-v1.0.config)
- [ADSLr G7 device tree used by unofficial build](https://github.com/andiwand250380-hash/cudy-lt700-openwrt/blob/firmware/cudy-lt700-v1.0/target/linux/ramips/dts/mt7621_adslr_g7.dts)

## Related

- [[01 Maps/Devices Map|Devices Map]]
- [[05 Network/Serial Console Setup|Serial Console Setup]]
- [[03 Devices/USB Serial Adapters|USB Serial Adapters]]
- [[03 Devices/Arris BGW210-700 Root and OpenWrt Research|Arris BGW210-700 Root and OpenWrt Research]]
