import fcntl, struct, sys, os, time, select
fd = os.open(sys.argv[1], os.O_RDONLY | os.O_NONBLOCK)
names = {0:'ABS_X',1:'ABS_Y',24:'ABS_PRESSURE',47:'MT_SLOT',48:'MT_TOUCH_MAJOR',49:'MT_TOUCH_MINOR',52:'MT_ORIENTATION',53:'MT_POSITION_X',54:'MT_POSITION_Y',55:'MT_TOOL_TYPE',57:'MT_TRACKING_ID',58:'MT_PRESSURE'}
for code, n in names.items():
    try:
        buf = fcntl.ioctl(fd, 0x80184540 + code, bytes(24))  # EVIOCGABS(code)
        v = struct.unpack('6i', buf)
        print(n, 'min', v[1], 'max', v[2], 'res', v[5])
    except OSError:
        pass
if len(sys.argv) > 2:
    end = time.time() + float(sys.argv[2]); xs=[]; ys=[]; n=0
    while time.time() < end:
        r, _, _ = select.select([fd], [], [], 0.5)
        if not r: continue
        data = os.read(fd, 24*64)
        for i in range(0, len(data), 24):
            _, _, t, c, v = struct.unpack('qqHHi', data[i:i+24])
            if t == 3 and c == 53: xs.append(v)
            if t == 3 and c == 54: ys.append(v)
            n += 1
    print('events', n, 'x range seen', (min(xs), max(xs)) if xs else None, 'y range seen', (min(ys), max(ys)) if ys else None)
