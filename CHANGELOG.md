# Changelog

## v0.3.0 — 2026-12-24
- Battery: PM8916 BMS-VM fuel gauge + stock b75-atl battery profile (2000 mAh, 3.4–4.35 V, 25 °C OCV table).
- Charger: smb358 on blsp_i2c4 via mainline smb347-charger (`CONFIG_CHARGER_SMB347=m`).
- Verified in a RAM test boot: battery 4.33 V, 100 %, charging, health good; charger online, fast charge 1300 mA / 4.36 V (the chip's existing settings, not changed by us); UPower reports the battery, so Phosh shows the level.
- Installed as kernel 6.12.1-r101 (pmaports commit f4deaff920) and verified over several reboots on 2026-12-24: BMS 82 %, charging, smb347_charger loaded at boot, UPower 82 % charging.
- Capacitive menu/back keys: `tools/y21l-touchkeys.py` + systemd service (uinput KEY_MENU/KEY_BACK from touches below y=1993); home key already handled by Phosh. Not yet confirmed by a hardware key test.
- Build note: pmbootstrap 3.11.1 failed on Alpine v3.24 APKINDEX (multi-line `p:`); 3.13.1 fixes it but needs the pmaports remote moved to `https://gitlab.nura.eco/nura/pmaports.git` (work folder migration 8→9).

## v0.2.0 — 2026-12-15
- Fresh install: postmarketOS v26.06, Phosh, systemd, from pmaports branch `y21l-v26.06` (pmaports commit 794e9c00a4), kernel 6.12.1-r100, device-vivo-y21l 5-r100.
- Verified on hardware: Phosh login and home screen, touch, GPU (`EGL driver name: msm`), power/volume keys, Wi-Fi.
- Why v26.06: Alpine edge on 2026-12-15 shipped libxml2 2.15.4 (`so:libxml2.so.16` only) while librsvg/appstream/gst-plugins-bad still needed `so:libxml2.so.2`, so no full GUI could be installed from edge.
- The previous install was lost: an in-place `apk upgrade -a` from August to December packages removed `/usr/bin/udevadm`.

## v0.1.1 — 2026-12-15
- Touchscreen: Synaptics S3202 via mainline rmi4 on blsp_i2c5 @0x20 (irq gpio13, reset gpio12 hog, vdd l16 2.85 V, F11 clip-y-high 1993).

## v0.1.0 — 2026-12-15
- Display on mainline: new Tianma NT35510S panel driver (init from stock DTB), MDP5 pingpong block added to `msm8x16_config` (base 0x70000), DSI PHY LDO mode, TE pin gpio24, GPU enabled.
- Installed on the old edge/systemd install as out-of-tree modules + DTB (superseded by v0.2.0).
