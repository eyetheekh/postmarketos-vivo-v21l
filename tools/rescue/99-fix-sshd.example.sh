#!/bin/sh
# One-off recovery hook (RAM boot only): repair the sshd drop-in on the real rootfs
f=/sysroot/etc/ssh/sshd_config.d/50-usb-proxy.conf
printf '# USB internet for package installs: allow ssh -R (remote forwarding only) for this user\nMatch User eyetheekh\n\tAllowTcpForwarding remote\n' > "$f"
echo "sshd drop-in repaired" > /sysroot/root/rescue-hook-ran
sync
