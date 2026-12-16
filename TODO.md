# TODO (postmarketOS focus; Cheip OS parked, see docs/Cheip_OS_runbook.md)

1. **Battery and charging**: works in a RAM test boot (2026-12-16); packaged in pmaports `y21l-v26.06` kernel 6.12.1-r101, waiting for `pmbootstrap build` + `sideload`. Later: decide float voltage (chip runs 4.36 V, battery rated 4.35 V; smb358 steps are 20 mV).
2. Brightness: PWM backlight from PM8916 MPP4 + enable gpio8.
3. Capacitive keys (menu/home/back) below touch y 1993.
4. Audio; suspend (`sleep-inhibitor.service` failed); modem (calls/SMS/data); vibration; camera; GPS.
5. Wi-Fi: HTTPS handshakes failed and larger pings dropped on one network once (2026-12-15); recheck.
6. RTC reads 1970; hold the kernel package against upgrades; upstream the MDP5 pingpong fix and the Y21L patch.

