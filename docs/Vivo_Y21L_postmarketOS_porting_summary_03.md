# Vivo Y21L (vivo-y21l, PD1309F_EX): progress, 2026-12-15

Goal: run Cheip OS (https://github.com/cheipstudio-cmyk/cheip-os) on this phone.

## Status

| Part | State |
|---|---|
| Display | **Works** on mainline, persistent across reboots (console login on screen) |
| Touch | **Works**, verified across the full panel (x 4–1119 of 1120, y 1–1993 of 1993) |
| GPU | Adreno 306 firmware loads, `/dev/dri/renderD128` exists; rendering untested |
| Wi-Fi, Bluetooth, sensors, USB networking | Worked before this session (unchanged) |
| Backlight brightness | Not done: on only because lk2nd leaves it on |
| Capacitive keys (menu/home/back) | Not done |
| Battery / charger | Not done |
| Cheip OS | Not started: blocked on init system (see below) |

Phone: postmarketOS edge, **systemd**, kernel `6.12.1-msm8916` (pmaports `linux-postmarketos-qcom-msm8916` 6.12.1-r6), reachable as `ssh vivo` (172.16.42.1 over USB).

## Hardware facts (from the stock PD1309F_EX DTB)

- Panel: **Tianma NT35510S, DSI command mode**, 480x854, 2 lanes. lk2nd shows `Panel: qcom,mdss_dsi_nt35510s_fwvga_cmd_tm`. The stock DTB also has a `_boe` node: a different panel with a different init sequence and reset timing.
- Panel reset GPIO 25, backlight enable GPIO 8, TE pin GPIO 24 (`mdp_vsync`), supplies vdd = `l17`, vddio = `l6` (not ldo12/ldo14 as summary 02 guessed). Backlight PWM comes from PM8916 MPP4.
- DSI PHY regulator: LDO mode (`qcom,regulator-ldo-mode` in stock).
- Touch: Synaptics S3202 (RMI4) on `blsp_i2c5` (i2c@78b9000) address `0x20`, IRQ GPIO 13, reset GPIO 12, vdd `l16`, vio `l6`. Sensor 1120x1993 maps to the LCD; rows below 1993 are the capacitive keys.
- Charger: `smb358` on `blsp_i2c4` (i2c@78b8000) `0x57`, IRQ GPIO 62; fuel gauge: PM8916 BMS.
- Panel answers over DSI: power mode `0x9c` (display on), ID `e9 80 00`, pixel format `0x77`.

## Root causes found (why the display was blank)

1. **Mainline bug, `drivers/gpu/drm/msm/disp/mdp5/mdp5_cfg.c`:** `msm8x16_config` has no `.pp` (pingpong) block, so its base is 0 and command-mode tear-check writes land at the start of the MDP register space. Every command-mode frame timed out (`pp done time out`, `flip_done timed out`). Fix: `.pp = { .count = 1, .base = { 0x70000 } }` (stock `qcom,mdss-pingpong-off = <0x71000>` minus the 0x1000 MDP offset; same as msm8x36). The 7.0 tree has the same gap.
2. **DSI PHY not in LDO mode.** With only fix 1 the screen still showed noise. Adding `qcom,dsi-phy-regulator-ldo-mode` to `&mdss_dsi0_phy` made the picture appear.
3. The driver in `panel-vivo-y21l-nt35510s.c` (summary 02) was written from the **BOE** node; this phone has the **TM** panel. The new driver replays the TM node's `qcom,mdss-dsi-on-command` (42 commands, converted by `gen_tm_seq.py`).
4. Video mode never worked, even with DOPCTR `DSIM` set (`b1 fc`). The driver uses command mode only.

Open question: in one test, register writes sent in DSI high-speed mode did not take effect (low-power writes did), yet pixel data arrives. Not explained yet.

## What is installed on the phone

- `/lib/modules/6.12.1-msm8916/updates/msm.ko.zst`: patched msm (pingpong fix). Takes priority over the stock module.
- `/lib/modules/6.12.1-msm8916/updates/panel-vivo-y21l-nt35510s-tm.ko.zst`: new panel driver.
- `/boot/msm8916-vivo-y21l.dtb` and `/boot/dtbs/qcom/msm8916-vivo-y21l.dtb`: new DTB (display, TE pin, LDO mode, touch, l16).
- Originals backed up in `/root/y21l-display-backup/` (both DTBs, `extlinux.conf`).
- Modules are unsigned: the kernel logs "module verification failed … tainting kernel" (harmless, `MODULE_SIG_FORCE` is off).

**Warning:** `apk upgrade` of `linux-postmarketos-qcom-msm8916` replaces the DTB and brings a new module directory: the display goes blank again. Hold that package until the patch is in the kernel package.

Revert: copy the two backed-up DTBs back, delete `/lib/modules/6.12.1-msm8916/updates/`, run `depmod -a`, reboot.

## Files in `display-test/`

| File | What |
|---|---|
| `y21l-display-6.12.1.patch` | All kernel changes against msm8916-mainline `msm8916/6.12.1` (DTS, mdp5_cfg.c, panel driver, Kconfig, Makefile) |
| `panel-vivo-y21l-nt35510s-tm.ko.zst`, `msm.ko.zst`, `msm8916-vivo-y21l.dtb` | The installed build |
| `panel-vivo-y21l-nt35510s-tm.debug.c` | Driver version with sysfs debug files (`raw`, `dcsread`, `dcsw`, `hs`, `pattern`) for bring-up |
| `gen_tm_seq.py` | Turns a stock DTB `on-command` into `mipi_dsi_*_multi` calls |
| `touchpaint.py` | Touch test: draws dots on `/dev/fb0` under each touch, logs coordinates |
| `rgb.raw` | 480x854 XRGB test pattern for `/dev/fb0` |
| `test_ldo.img` | Last RAM-boot test image (stock kernel + new DTB, `modprobe.blacklist=msm`) |

Build notes (no root needed on this PC): kernel.org LLVM 23 toolchain, flex/bison/libssl/libelf headers extracted from `.deb` files, phone's `/proc/config.gz` as the config, `LOCALVERSION=` set so vermagic matches `6.12.1-msm8916`, `KBUILD_MODPOST_WARN=1` for module-only builds. Keep `DEBUG_INFO_BTF*` enabled or `struct module` size differs and modules fail to load.

Test-boot without flashing: from lk2nd fastboot (`reboot bootloader`), `fastboot boot <img>` with kernel = `/boot/vmlinuz` + appended DTB, ramdisk = `/boot/initramfs`, base `0x80000000`, kernel offset `0x8000`, ramdisk offset `0x02000000`, tags `0x100`, pagesize 2048. A reboot returns to the installed system. If `fastboot` hangs, a USB reset of the device (`USBDEVFS_RESET`) recovers it.

## Cheip OS findings

- Cheip OS is **OpenRC only**: the shell runs from `/etc/init.d/cheip-shell` (`openrc-run`), its post-install uses `rc-update` and `/etc/inittab`. No systemd support anywhere in the repo. This install is systemd.
- Prebuilt aarch64 packages exist in Cheip's OTA repo `https://cheipstudio-cmyk.github.io/cheip-os/ota/stable`: `cheip-shell` 0.6.40, `postmarketos-ui-cheip` (pulls in waydroid, webkit2gtk-6.0, gtk4, NetworkManager…). No Rust build needed.
- Official route (docs/PORTING.md step 3): `sh scripts/pmaports-cheip.sh` then `pmbootstrap install --zap` with UI `cheip`.

## TODO

1. **Pick the Cheip OS route** (open decision; base is now v26.06 + systemd, Cheip is OpenRC and built against edge):
   - A (recommended): put the patch into pmaports `linux-postmarketos-qcom-msm8916` (new pkgrel, `CONFIG_DRM_PANEL_VIVO_Y21L_NT35510S_TM=m`) on a branch, set `deviceinfo_gpu_accelerated`, reinstall with **OpenRC** via pmbootstrap (needs host sudo, wipes the current install), then add the Cheip OTA repo and `apk add postmarketos-ui-cheip`.
   - B: keep systemd, install `cheip-shell` from the OTA repo, start `cheip-session` with a hand-written systemd unit (unsupported).
2. Give the phone internet: SSH reverse tunnel + local proxy over USB, or Wi-Fi.
3. Backlight brightness: PWM from PM8916 MPP4 + enable GPIO 8 (currently a GPIO hog).
4. Capacitive keys: sensor rows above y 1993 (stock virtual keys: menu, home, back at LCD y 893).
5. Battery/charger: `smb358` + PM8916 BMS.
6. Explain the HS-mode command write failure.
7. Clean up for upstream: driver author/copyright, panel compatible string and DT binding, send the `mdp5_cfg.c` pingpong fix upstream, report to the msm8916-mainline / pmOS Y21L maintainer.
8. Then the Cheip port itself: `devices/vivo-y21l/` with `device.json`, kernel patches, `install.json`, README (docs/OFFICIAL-PORTS.md).

## Update 2026-12-15 evening: fresh install with Phosh

- The in-place `apk upgrade -a` (to install Phosh on the August install) broke that system: `/usr/bin/udevadm` went missing (likely the /usr-merge step of the upgrade), so udev, the display driver and SSH never started. Recovered access with a RAM-booted rescue initramfs (root shell over USB on port 2323), then reinstalled instead of repairing.
- Edge could not install any full GUI on 2026-12-15: Alpine edge `libxml2` 2.15.4 provides only `so:libxml2.so.16`, while `librsvg`, `appstream`, `gst-plugins-bad` still need `so:libxml2.so.2`.
- **Current install: postmarketOS v26.06, Phosh, systemd**, built from pmaports branch `y21l-v26.06` (commit 794e9c00a4) in `~/.local/var/pmbootstrap/cache_git/pmaports`: the display/touch patch is in `linux-postmarketos-qcom-msm8916` 6.12.1-r100 and `device-vivo-y21l` 5-r100 (`deviceinfo_gpu_accelerated="true"`). Edge variant: branch `y21l-display-touch`.
- Verified: Phosh login and home screen, touch works, `phoc` reports `EGL driver name: msm` (GPU hardware rendering, `gpu-irq` counting). About 350 MB RAM free at the home screen.
- Keep the local pkgrel above the binary repo's (`r100`), or pmbootstrap installs the unpatched binary kernel.
