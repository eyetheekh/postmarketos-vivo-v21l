import fcntl,os,subprocess,re,sys
out=subprocess.check_output(['lsusb']).decode()
m=re.search(r'Bus (\d+) Device (\d+): ID 18d1:d00d',out)
if not m: sys.exit('no fastboot device')
fd=os.open('/dev/bus/usb/%s/%s'%(m.group(1),m.group(2)),os.O_WRONLY); fcntl.ioctl(fd,0x5514); print('reset ok')
