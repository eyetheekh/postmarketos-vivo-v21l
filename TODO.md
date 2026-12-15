# TODO (postmarketOS focus; Cheip OS parked, see docs/Cheip_OS_runbook.md)

1. **Battery and charging** (in progress; DT in `patches/wip/0003-vivo-y21l-battery-charger.patch`, test files in `../battery-test/`, NOT yet booted): `smb358` charger on blsp_i2c4 @0x57 (irq gpio62) with mainline `smb347-charger` (`summit,smb358`, needs `CONFIG_CHARGER_SMB347`), PM8916 BMS-VM fuel gauge (`CONFIG_BATTERY_PM8916_BMS_VM=m`), battery B-75 2100 mAh 4.35 V.
2. Brightness: PWM backlight from PM8916 MPP4 + enable gpio8.
3. Capacitive keys (menu/home/back) below touch y 1993.
4. Audio; suspend (`sleep-inhibitor.service` failed); modem (calls/SMS/data); vibration; camera; GPS.
5. Wi-Fi: HTTPS handshakes failed and larger pings dropped on one network once (2026-12-15); recheck.
6. RTC reads 1970; hold the kernel package against upgrades; upstream the MDP5 pingpong fix and the Y21L patch.

## Battery test, next session

Files in `../battery-test/` (not in git): `test_bat.img` (installed v26.06 kernel + initramfs + new DTB), `smb347-charger.ko` (built with kernel.org GCC 15.2 against the phone's config, vermagic `6.12.1-msm8916 SMP preempt mod_unload aarch64`), `msm8916-vivo-y21l.dtb`, `phone2606.config`.

1. Before the driver: `i2cdump -y <bus> 0x57` to record the smb358 defaults (i2c-tools is installed on the phone).
2. `reboot bootloader`, `fastboot boot test_bat.img` (non-persistent).
3. Check `pm8916_bms_vm` binds (battery in `/sys/class/power_supply`), then `insmod smb347-charger.ko`, check usb supply online / charging status.
4. Only then consider setting `constant-charge-current-max-microamp` (stock 1300 mA) and `constant-charge-voltage-max-microvolt` (stock float 4350 mV).
5. If good: add `CONFIG_CHARGER_SMB347=m` and the DT patch to the pmaports kernel package, rebuild, tag v0.3.0.
