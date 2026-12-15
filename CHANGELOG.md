# Changelog

## v0.2.0 — 2026-12-15
- Fresh install: postmarketOS v26.06, Phosh, systemd, from pmaports branch `y21l-v26.06` (pmaports commit 007edce02b), kernel 6.12.1-r100, device-vivo-y21l 5-r100.
- Verified on hardware: Phosh login and home screen, touch, GPU (`EGL driver name: msm`), power/volume keys, Wi-Fi.
- Why v26.06: Alpine edge on 2026-12-15 shipped libxml2 2.15.4 (`so:libxml2.so.16` only) while librsvg/appstream/gst-plugins-bad still needed `so:libxml2.so.2`, so no full GUI could be installed from edge.
- The previous install was lost: an in-place `apk upgrade -a` from August to December packages removed `/usr/bin/udevadm`.

## v0.1.1 — 2026-12-15
- Touchscreen: Synaptics S3202 via mainline rmi4 on blsp_i2c5 @0x20 (irq gpio13, reset gpio12 hog, vdd l16 2.85 V, F11 clip-y-high 1993).

## v0.1.0 — 2026-12-15
- Display on mainline: new Tianma NT35510S panel driver (init from stock DTB), MDP5 pingpong block added to `msm8x16_config` (base 0x70000), DSI PHY LDO mode, TE pin gpio24, GPU enabled.
- Installed on the old edge/systemd install as out-of-tree modules + DTB (superseded by v0.2.0).
