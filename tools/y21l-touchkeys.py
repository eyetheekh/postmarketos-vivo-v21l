#!/usr/bin/env python3
# Vivo Y21L capacitive keys: menu / home / back are drawn below the LCD and
# sit inside the touchscreen's area. The DT clips the touchscreen at
# y = 1993 (syna,clip-y-high), so a press on the keys arrives as a touch at
# y == 1993. Home (middle) already works through Phosh's home bar, so only
# the left (menu) and right (back) keys are turned into key presses here,
# through a uinput device. The touch itself still reaches the compositor
# (a tap on the bottom corners does nothing in Phosh).
#
# ponytail: a finger on the very bottom display row (raw y >= 1993) also
# counts as a key; add a raw y threshold with the clip removed if that bites.
import fcntl, os, re, select, struct, sys, time

Y_KEYS = 1993                     # syna,clip-y-high in the DT
X_MAX = 1120                      # touchscreen x range
KEY_MENU, KEY_BACK = 139, 158     # linux/input-event-codes.h
ZONES = [(0, X_MAX // 3, KEY_MENU), (2 * X_MAX // 3, X_MAX + 1, KEY_BACK)]

EV_SYN, EV_KEY, EV_ABS = 0, 1, 3
ABS_MT_SLOT, ABS_MT_POSITION_X, ABS_MT_POSITION_Y, ABS_MT_TRACKING_ID = 47, 53, 54, 57
EVENT = struct.Struct('llHHi')    # struct input_event (64-bit time)


def key_for(x, y):
    """Key code for a touch that starts at (x, y), or None."""
    if y < Y_KEYS:
        return None
    for lo, hi, code in ZONES:
        if lo <= x < hi:
            return code
    return None


class Tracker:
    """Turns multitouch frames into (code, pressed) key events."""

    def __init__(self):
        self.slot, self.x, self.y, self.new, self.held = 0, {}, {}, set(), {}

    def feed(self, etype, code, value):
        out = []
        if etype == EV_ABS:
            if code == ABS_MT_SLOT:
                self.slot = value
            elif code == ABS_MT_TRACKING_ID:
                if value == -1:
                    key = self.held.pop(self.slot, None)
                    if key:
                        out.append((key, 0))
                    self.new.discard(self.slot)
                else:
                    self.new.add(self.slot)
            elif code == ABS_MT_POSITION_X:
                self.x[self.slot] = value
            elif code == ABS_MT_POSITION_Y:
                self.y[self.slot] = value
        elif etype == EV_SYN and code == 0:
            for s in self.new:
                key = key_for(self.x.get(s, -1), self.y.get(s, -1))
                if key:
                    self.held[s] = key
                    out.append((key, 1))
            self.new.clear()
        return out


def find_touchscreen():
    with open('/proc/bus/input/devices') as f:
        for block in f.read().split('\n\n'):
            if 's3202' in block:
                m = re.search(r'\bevent\d+', block)
                if m:
                    return '/dev/input/' + m.group()
    sys.exit('Synaptics s3202 touchscreen not found')


def make_keyboard():
    ui = os.open('/dev/uinput', os.O_WRONLY | os.O_NONBLOCK)
    fcntl.ioctl(ui, 0x40045564, EV_KEY)              # UI_SET_EVBIT
    for _, _, code in ZONES:
        fcntl.ioctl(ui, 0x40045565, code)            # UI_SET_KEYBIT
    setup = struct.pack('HHHH80sI', 0x19, 0, 0, 1, b'Vivo Y21L touch keys', 0)
    fcntl.ioctl(ui, 0x405c5503, setup)               # UI_DEV_SETUP
    fcntl.ioctl(ui, 0x5501)                          # UI_DEV_CREATE
    return ui


def emit(ui, code, value):
    now = time.time()
    sec, usec = int(now), int((now % 1) * 1e6)
    os.write(ui, EVENT.pack(sec, usec, EV_KEY, code, value) + EVENT.pack(sec, usec, EV_SYN, 0, 0))


def main():
    ts = os.open(find_touchscreen(), os.O_RDONLY)
    ui, tracker = make_keyboard(), Tracker()
    while True:
        select.select([ts], [], [])
        data = os.read(ts, EVENT.size * 64)
        for i in range(0, len(data) - EVENT.size + 1, EVENT.size):
            _, _, etype, code, value = EVENT.unpack_from(data, i)
            for key, pressed in tracker.feed(etype, code, value):
                emit(ui, key, pressed)


def selftest():
    t = Tracker()
    frame = lambda *evs: [k for e in evs for k in t.feed(*e)]
    down = lambda x, y: frame((EV_ABS, ABS_MT_SLOT, 0), (EV_ABS, ABS_MT_TRACKING_ID, 7),
                              (EV_ABS, ABS_MT_POSITION_X, x), (EV_ABS, ABS_MT_POSITION_Y, y), (EV_SYN, 0, 0))
    up = lambda: frame((EV_ABS, ABS_MT_SLOT, 0), (EV_ABS, ABS_MT_TRACKING_ID, -1), (EV_SYN, 0, 0))
    assert down(150, 1993) == [(KEY_MENU, 1)] and up() == [(KEY_MENU, 0)]
    assert down(970, 1993) == [(KEY_BACK, 1)] and up() == [(KEY_BACK, 0)]
    assert down(560, 1993) == [] and up() == []          # home: left to Phosh
    assert down(150, 1500) == [] and up() == []          # normal touch
    assert re.search(r'\bevent\d+', 'H: Handlers=event3 ').group() == 'event3'
    print('selftest ok')


if __name__ == '__main__':
    selftest() if sys.argv[1:] == ['--selftest'] else main()
