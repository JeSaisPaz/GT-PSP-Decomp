#!/usr/bin/env python3
"""Client for gt_headless --control (runtime/app/headless_control.hpp).

  ctl.py SOCKET CMD...     each CMD is one line, e.g. "run 1000000", "shot /tmp/a.png", plus
                           "tap BUTTONS [HOLD_US [WAIT_US]]" (default 100000 700000)
"""
import socket
import sys
import time


class Ctl:
    def __init__(self, path, timeout=10):
        self.path = path
        deadline = time.time() + timeout
        while True:
            self.s = socket.socket(socket.AF_UNIX)
            try:
                self.s.connect(path)
                break
            except OSError:
                self.s.close()
                if time.time() > deadline:
                    raise
                time.sleep(0.05)
        self.f = self.s.makefile("rw")

    def ask(self, line):
        """The game's reply to `line`, whatever it says; empty when the game ended."""
        self.f.write(line + "\n")
        self.f.flush()
        return self.f.readline().rstrip("\n")

    def cmd(self, line):
        r = self.ask(line)
        if not r.startswith("ok"):
            raise RuntimeError(f"{line!r}: {r or 'the game process ended'}")
        return r[3:]

    def run(self, us):
        return int(self.cmd(f"run {us}"))

    def tap(self, buttons, hold=100000, wait=700000):
        self.cmd("pad " + buttons)
        self.run(hold)
        self.cmd("pad")
        return self.run(wait)

    def peek(self, addr, n):
        return bytes.fromhex(self.cmd(f"peek {addr:#x} {n}"))

    def quit(self):
        try:
            self.cmd("quit")
        except (RuntimeError, OSError):
            pass


def main():
    c = Ctl(sys.argv[1])
    for line in sys.argv[2:]:
        if line.startswith("tap "):
            words = line.split()[1:]
            times = [int(w) for w in words if w.isdigit()]
            print(c.tap(" ".join(w for w in words if not w.isdigit()), *times))
        else:
            print(c.cmd(line))


if __name__ == "__main__":
    main()
