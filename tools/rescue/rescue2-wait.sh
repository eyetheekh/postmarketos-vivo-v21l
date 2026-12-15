#!/bin/bash
# Wait for lk2nd fastboot, RAM-boot rescue2.img, wait for the rescue shell on port 2323.
S=${WORK:-$HOME/y21l-work}
for i in $(seq 1 900); do lsusb | grep -q 18d1:d00d && break; sleep 2; done
lsusb | grep -q 18d1:d00d || { echo "timeout: no fastboot"; exit 1; }
echo "fastboot seen $(date +%T)"; sleep 2
for t in 1 2 3; do
  if timeout 25 fastboot boot ${RESCUE_IMG:?set RESCUE_IMG} 2>&1 | grep -q Finished; then echo "rescue2 booted"; break; fi
  echo "attempt $t failed, usb reset"; python3 -I "$(dirname "$0")/../usbreset.py"; sleep 3
done
for i in $(seq 1 60); do echo "echo RESCUE_OK; uname -r" | timeout 5 nc -q 2 172.16.42.1 2323 2>/dev/null | grep -q RESCUE_OK && { echo "rescue shell up $(date +%T)"; exit 0; }; sleep 3; done
echo "rescue shell not reachable"; exit 1
