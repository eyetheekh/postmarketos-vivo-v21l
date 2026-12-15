# Conversation Summary: Porting postmarketOS to Vivo Y21L (PD1309F_EX)

## Objective

Get a fully functional postmarketOS installation running on the **Vivo
Y21L (MSM8916 / PD1309F_EX)** with display, touchscreen, GNOME Mobile
(or another touch UI), a mainline Linux kernel, and working DRM/KMS.

## Hardware

-   Device: Vivo Y21L
-   Codename: `vivo-y21l`
-   SoC: Qualcomm MSM8916
-   Bootloader unlocked
-   lk2nd installed
-   Fastboot working

## postmarketOS Installation

Installed successfully using pmbootstrap edge.

Configuration: - Channel: edge - Device: vivo-y21l - Username:
eyetheekh - Audio: PulseAudio - WiFi: wpa_supplicant - USB profile:
developer - Service manager: systemd/OpenRC (both tried)

## UIs Tested

### GNOME Mobile

-   Boots
-   SSH works
-   No display

### Buffyboard

-   Rebuilt and installed
-   Same result

### Console UI

Verified installed:

``` sh
apk info | grep postmarketos-ui
postmarketos-ui-console
```

Still no display.

## Flashing

Used:

``` sh
pmbootstrap flasher flash_rootfs
pmbootstrap flasher flash_kernel
```

Also flashed directly with stock fastboot.

## Recovery

Unable to enter lk2nd recovery. Power + VolDown always enters stock
fastboot.

## Working Components

-   Kernel boots
-   Root filesystem
-   SSH over USB (172.16.42.1)
-   USB networking
-   WiFi firmware (wcn36xx)
-   Bluetooth firmware
-   Sensors (YAS533)
-   Remoteproc

## Broken Components

### Display

-   No `/dev/fb0`
-   No `/dev/dri`

### Touchscreen

Only power/reset/GPIO buttons detected.

### GPU

`modprobe msm` succeeds but `/dev/dri` is never created.

### GDM

Reports:

    Gdm: It appears that your system does not have a primary GPU

## Deviceinfo Investigation

-   `deviceinfo_no_framebuffer="true"`
-   No `deviceinfo_drm`
-   pmbootstrap hides graphical UIs because DRM is not declared.

## Vendor Firmware Analysis

Extracted DTBs from: `PD1309F_EX_A_1.17.2-update-full_1546069741.zip`

Relevant DTB: `06_dtbdump_...PD1309F_EX.dtb`

## Findings from Vendor DTS

### Touchscreen

-   Synaptics RMI4
-   Synaptics 3202

### Display Panel

    qcom,mdss_dsi_nt35510s_fwvga_cmd_tm

Properties: - Project: `pd1309f_ex` - Resolution: 480×854 - 60 Hz - DSI
command mode

Vendor DTS contains: - Full DSI initialization sequence - Panel
timings - Reset sequence - PWM/backlight configuration - Power-off
sequence

## Kernel Investigation

MSM DRM module exists:

    drivers/gpu/drm/msm/msm.ko

Loads successfully, but `/dev/dri` never appears.

## Mainline Linux Investigation

Found:

    drivers/gpu/drm/panel/panel-novatek-nt35510.c

Kernel option:

    CONFIG_DRM_PANEL_NOVATEK_NT35510

The Vivo NT35510S/Tianma panel variant is not yet supported.

## Current Root Cause

    Mainline kernel
            ↓
    No matching NT35510S panel variant
            ↓
    Panel never initializes
            ↓
    MSM DRM probe fails
            ↓
    No /dev/dri
            ↓
    No framebuffer
            ↓
    No console/UI

## Workarounds Attempted

-   GNOME Mobile
-   Buffyboard
-   Console UI
-   systemd/OpenRC
-   Manual `modprobe msm`
-   Rebuilding rootfs
-   Reflashing
-   lk2nd recovery attempts
-   SSH debugging
-   Device tree inspection
-   Vendor DTB extraction

None restored display.

## Current Status

Headless Linux system.

Working: - SSH - USB networking - Linux userspace - Kernel - Storage -
WiFi firmware - Bluetooth firmware

Broken: - Display - Touchscreen - DRM/KMS - Wayland/X11 - Framebuffer

## Next Potential Solutions

1.  Extend `panel-novatek-nt35510.c` for the Vivo NT35510S/Tianma panel.
2.  Verify `CONFIG_DRM_PANEL_NOVATEK_NT35510` is enabled.
3.  Compare with existing NT35510-based devices.
4.  As a last resort, port the vendor Qualcomm MDSS panel
    implementation.

## Estimated Effort

-   Success probability: \~60--70%
-   Estimated effort: 40--100 hours.
