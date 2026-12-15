#!/bin/bash
# usage: PHONE_PW=... testboot.sh <boot.img>  -- reboot phone to lk2nd fastboot, fastboot-boot image, wait for ssh
IMG=$1; S=${WORK:-$HOME/y21l-work}
if ssh -o ConnectTimeout=3 -o BatchMode=yes vivo true 2>/dev/null; then
  ssh -o ConnectTimeout=3 vivo "echo '$PHONE_PW' | sudo -S -p '' reboot bootloader" >/dev/null 2>&1
fi
for i in $(seq 1 60); do lsusb | grep -q 18d1:d00d && break; sleep 3; done
lsusb | grep -q 18d1:d00d || { echo "no fastboot device"; exit 1; }
sleep 2
for t in 1 2 3; do
  if timeout 25 fastboot boot "$IMG" 2>&1 | grep -q "Finished"; then echo "booted $IMG"; break; fi
  echo "fastboot boot attempt $t failed, usb reset"; python3 -I "$(dirname "$0")/usbreset.py"; sleep 3
done
for i in $(seq 1 40); do ssh -o ConnectTimeout=3 -o BatchMode=yes vivo true 2>/dev/null && { echo "ssh up"; exit 0; }; sleep 3; done
echo "ssh not up"; exit 1
