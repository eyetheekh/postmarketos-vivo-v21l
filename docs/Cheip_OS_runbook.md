# Cheip OS on the Vivo Y21L: runbook for later

Parked on 2026-12-15 to focus on postmarketOS. Facts below were checked that day.

## Facts

- Cheip OS = packages on top of postmarketOS, not a separate image: `cheip-shell` (Rust shell, prebuilt in CI) and `postmarketos-ui-cheip` (meta package; pulls waydroid, webkit2gtk-6.0, gtk4, NetworkManager, xdg-desktop-portal).
- **OpenRC only.** The shell starts from `/etc/init.d/cheip-shell` (`openrc-run`, `supervise-daemon`); `postmarketos-ui-cheip.post-install` runs `rc-update add …` for networkmanager, modemmanager, bluetooth, cheip-shell, cheip-bootcheck, cheip-firmware, cheip-usb and comments out `tty1` in `/etc/inittab`. No systemd support in the repo. `cheip-shell` also depends on `rmtfs-openrc` and `bluez-alsa-openrc`.
- Prebuilt aarch64 packages: OTA repo `https://cheipstudio-cmyk.github.io/cheip-os/ota/stable` (2026-12-15: `cheip-shell` 0.6.40-r0, `postmarketos-ui-cheip` 0.6.40-r0, `cheip-app-calculator` 1.0.0-r0). Signing key: `keys/cheip-os.rsa.pub` in the cheip-os repo.
- Built against Alpine/pmOS **edge**. Mixing with a v26.06 base may hit library mismatches (unverified).
- The official route (docs/PORTING.md step 3) is `sh scripts/pmaports-cheip.sh` (copies `packaging/` into pmaports, sets version, `pmbootstrap config ui cheip`) then `pmbootstrap install --zap`. That builds `cheip-shell` from source unless the tarball carries `prebuilt/cheip-shell-aarch64`.
- Device-specific hooks in Cheip are Lumia-only (`lumia()` checks `qcom,msm8(2|9)26`); other phones skip them.

## What this phone needs first (already solved)

Display, touch and GPU work only with the kernel patch in pmaports: branch `y21l-v26.06` (v26.06) or `y21l-display-touch` (edge) in `~/.local/var/pmbootstrap/cache_git/pmaports`, kernel `linux-postmarketos-qcom-msm8916` 6.12.1-**r100** (keep the local pkgrel above the binary repo's or pmbootstrap installs the unpatched binary). Patch file: `display-test/y21l-display-6.12.1.patch`.

## Runbook (when coming back)

1. Check the edge repo is installable again: Alpine edge `librsvg`/`appstream` must not need the missing `so:libxml2.so.2` (it was broken on 2026-12-15; `work/uicheck.py`-style check or just try `pmbootstrap install`).
2. Clone cheip-os (`git clone https://github.com/cheipstudio-cmyk/cheip-os`), read its `docs/PORTING.md` and `docs/OTA.md` again (they change often).
3. pmaports on edge with the Y21L patch: `git switch y21l-display-touch`, rebase onto current `main` if needed, keep kernel pkgrel above the binary repo.
4. `pmbootstrap init`: channel `edge`, device `vivo-y21l`, service manager **openrc**.
5. Either:
   - official: `sh scripts/pmaports-cheip.sh` (from the cheip-os checkout) then `pmbootstrap install --zap`; or
   - quicker: install UI `console` with openrc, flash, then on the phone add the OTA repo line and key to `/etc/apk/repositories` / `/etc/apk/keys/`, and `apk add postmarketos-ui-cheip` (needs internet on the phone).
6. Flash from lk2nd fastboot: `pmbootstrap flasher flash_rootfs`, `pmbootstrap flasher flash_kernel`, `fastboot reboot`.
7. Done when the phone starts into the Cheip OS lock screen; then `devices/vivo-y21l/` (device.json, kernel patches, install.json, README) per docs/OFFICIAL-PORTS.md.

## Lessons from this port

- Never `apk upgrade -a` an install that is months behind without a backup: on 2026-12-15 it lost `/usr/bin/udevadm` (likely during the /usr merge) and the phone stopped bringing up the display and SSH.
- Validate config before reloading a daemon (`sshd -t` before `reload`); a bad sshd drop-in locked SSH out once.
- Rescue without SSH: RAM-boot (`fastboot boot`) the stock kernel + DTB + initramfs with an extra cpio appended that adds a `/hooks-cleanup/` script; busybox-extras `tcpsvd`/`telnetd` in the initramfs give a root shell over USB (172.16.42.1) with the rootfs at `/sysroot`.
