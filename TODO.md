# TODO (postmarketOS focus; Cheip OS parked, see docs/Cheip_OS_runbook.md)

1. **Battery and charging** (in progress): `smb358` charger on blsp_i2c4 @0x57 (irq gpio62) with mainline `smb347-charger` (`summit,smb358`, needs `CONFIG_CHARGER_SMB347`), PM8916 BMS-VM fuel gauge (`CONFIG_BATTERY_PM8916_BMS_VM=m`), battery B-75 2100 mAh 4.35 V.
2. Brightness: PWM backlight from PM8916 MPP4 + enable gpio8.
3. Capacitive keys (menu/home/back) below touch y 1993.
4. Audio; suspend (`sleep-inhibitor.service` failed); modem (calls/SMS/data); vibration; camera; GPS.
5. Wi-Fi: HTTPS handshakes failed and larger pings dropped on network CISIH once (2026-12-15); recheck.
6. RTC reads 1970; hold the kernel package against upgrades; upstream the MDP5 pingpong fix and the Y21L patch.
