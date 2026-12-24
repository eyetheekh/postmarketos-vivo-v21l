#!/bin/sh
# RAM-boot rescue only: root shell over the USB network before switch_root.
#   raw shell:  nc 172.16.42.1 2323      telnet: telnet 172.16.42.1
# Boot continues normally after: touch /tmp/continue-boot
mkdir -p /dev/pts
mount -t devpts devpts /dev/pts 2>/dev/null
/bin/busybox-extras telnetd -p 23 -l /bin/sh
/bin/busybox-extras tcpsvd -E 0.0.0.0 2323 /bin/sh -c 'exec /bin/sh 2>&1' &
echo "pmOS rescue: shell on 172.16.42.1:2323 (nc) and :23 (telnet)" > /dev/kmsg
while [ ! -e /tmp/continue-boot ]; do sleep 1; done
kill %1 2>/dev/null
killall telnetd tcpsvd 2>/dev/null
exit 0
