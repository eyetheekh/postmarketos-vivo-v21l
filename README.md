# Vivo Y21L (vivo-y21l) on mainline Linux / postmarketOS

Port notes, patches and tools for the Vivo Y21L (PD1309F_EX, Qualcomm MSM8916, 1 GB RAM).

## Current state (v0.2.0, 2026-12-15)

postmarketOS **v26.06 + Phosh + systemd**, kernel `linux-postmarketos-qcom-msm8916` 6.12.1-r100 built with `patches/kernel/0002-vivo-y21l-display-touch.patch`.

| Works | Not yet |
|---|---|
| Display (Tianma NT35510S, DSI command mode), touch (Synaptics S3202), GPU (freedreno, EGL driver `msm`), Phosh, power/volume keys, Wi-Fi, USB networking/SSH, battery/charging status | Brightness control, capacitive menu/back keys (service installed, untested), audio, suspend, modem, camera, GPS (see `TODO.md`) |

## Layout

| Path | What |
|---|---|
| `docs/` | Porting summaries 01–03 (01/02 are older and partly wrong: BOE panel, ldo12/ldo14), Cheip OS runbook |
| `patches/kernel/` | Kernel patch against msm8916-mainline `v6.12.1-msm8916` |
| `patches/pmaports/v26.06/`, `patches/pmaports/edge/` | `git format-patch` output of the pmaports branches `y21l-v26.06` and `y21l-display-touch` |
| `tools/` | Panel init-sequence generator, touch test, USB proxy, UI dependency checker, fastboot test-boot helper, USB reset |
| `tools/rescue/` | RAM-boot rescue: initramfs hook giving a root shell over USB |
| `tools/debug/` | Panel driver variant with sysfs debug files (raw DSI writes, DCS reads, GRAM pattern) |

## Build and install (what produced v0.2.0)

```sh
git -C ~/.local/var/pmbootstrap/cache_git/pmaports switch y21l-v26.06   # or: git am patches/pmaports/v26.06/*.patch onto origin/v26.06
pmbootstrap init        # channel v26.06, device vivo-y21l, UI phosh, systemd
pmbootstrap install
# phone in lk2nd fastboot (Power 10-15 s, then hold Volume Down after the vibration)
pmbootstrap flasher flash_rootfs && pmbootstrap flasher flash_kernel && fastboot reboot
```

Keep the local kernel `pkgrel` above the binary repo's (here r100 vs r5/r7), or pmbootstrap installs the unpatched binary kernel.

Not in git: vendor firmware, stock boot/recovery images and DTBs, the kernel tree, build outputs.

## License

GPL-2.0 (see `LICENSE`), matching the Linux kernel the patches apply to.
