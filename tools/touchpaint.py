# Draw a dot on /dev/fb0 under each touch and log raw coordinates.
# usage: touchpaint.py /dev/input/eventN seconds logfile
import fcntl, mmap, os, select, struct, sys, time
W, H, BPP = 480, 854, 4
dev, secs, log = sys.argv[1], float(sys.argv[2]), open(sys.argv[3], 'w', buffering=1)
fd = os.open(dev, os.O_RDONLY | os.O_NONBLOCK)
def absmax(code):
    return struct.unpack('6i', fcntl.ioctl(fd, 0x80184540 + code, bytes(24)))[2]
mx, my = absmax(53), absmax(54)
fb = os.open('/dev/fb0', os.O_RDWR)
mem = mmap.mmap(fb, W * H * BPP)
mem[:] = b'\x00' * (W * H * BPP)            # black canvas
for x in range(W):                          # white border frame to show the edges
    for y in (0, H - 1):
        mem[(y * W + x) * 4:(y * W + x) * 4 + 4] = b'\xff\xff\xff\x00'
for y in range(H):
    for x in (0, W - 1):
        mem[(y * W + x) * 4:(y * W + x) * 4 + 4] = b'\xff\xff\xff\x00'
colors = [b'\x00\x00\xff\x00', b'\x00\xff\x00\x00', b'\xff\x00\x00\x00', b'\x00\xff\xff\x00']
slot, pos = 0, {}
end = time.time() + secs
log.write('max %d %d\n' % (mx, my))
while time.time() < end:
    if not select.select([fd], [], [], 0.5)[0]:
        continue
    data = os.read(fd, 24 * 64)
    for i in range(0, len(data), 24):
        _, _, t, c, v = struct.unpack('qqHHi', data[i:i + 24])
        if t == 3 and c == 47: slot = v
        elif t == 3 and c == 53: pos.setdefault(slot, [None, None])[0] = v
        elif t == 3 and c == 54: pos.setdefault(slot, [None, None])[1] = v
        elif t == 0 and c == 0:
            for s, (x, y) in pos.items():
                if x is None or y is None: continue
                px, py = x * (W - 1) // mx, y * (H - 1) // my
                log.write('slot %d raw %d %d px %d %d\n' % (s, x, y, px, py))
                col = colors[s % 4]
                for dy in range(-4, 5):
                    for dx in range(-4, 5):
                        qx, qy = px + dx, py + dy
                        if 0 <= qx < W and 0 <= qy < H:
                            o = (qy * W + qx) * 4
                            mem[o:o + 4] = col
mem.flush()
