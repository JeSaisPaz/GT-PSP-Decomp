#!/usr/bin/env python3
"""Capture an HLE call trace from PPSSPP v2.0 as JSONL.


Two passes, both log-only (no pausing except the segment stop):
  A. entry breakpoints on every import stub record args, thread and caller $ra.
  B. entry plus return breakpoints on every $ra seen in A record v0, so indirect
     calls (LwMutex, mutex, callbacks) are captured as well as direct calls.
"""
import argparse, json, re, socket, struct, sys, time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools" / "ppsspp"))
import ppsspp_ctl as pp

RAM_BASE = 0x08804000
USER_RAM = 0x08800000
USER_RAM_SIZE = 0x01800000
STUB_MASK_LO = 0x08c7a7f8
STUB_MASK_HI = 0x08c7b240
DATA_HASH_BASE = 0x08cdc500
DATA_HASH_SIZE = 0x0009afac
FNV_OFFSET = 0xcbf29ce484222325
FNV_PRIME = 0x100000001b3
MASK64 = (1 << 64) - 1


def fnv1a64(data: bytes) -> str:
    h = FNV_OFFSET
    for b in data:
        h = ((h ^ b) * FNV_PRIME) & MASK64
    return "%016x" % h


def load_imports():
    rows = json.loads((ROOT / "tools" / "trace" / "imports.json").read_text())
    by_stub = {r["stub_ram"]: r for r in rows}
    return rows, by_stub


def scan_call_sites(rows):
    stubs = {r["stub_va"]: r for r in rows}
    data = (ROOT / "build" / "EBOOT.dec.BIN").read_bytes()
    text_va, text_off, text_size = 0x28, 0x28 + 0xc0, 0x4767b4
    sites = {}
    for i in range(0, text_size, 4):
        w = struct.unpack_from("<I", data, text_off + i)[0]
        if (w >> 26) & 0x3f != 3:
            continue
        pc = text_va + i
        target = ((w & 0x03ffffff) << 2) | ((pc + 4) & 0xf0000000)
        rec = stubs.get(target)
        if rec is not None:
            sites[RAM_BASE + pc + 8] = rec
    return sites


def _fnv_update(h: int, b: int) -> int:
    return ((h ^ b) * FNV_PRIME) & MASK64


def hash_masked(ram: bytes, base: int, size: int) -> str:
    """FNV-1a 64 over ram[addr-USER_RAM] for addr in [base, base+size),
    with .sceStub.text masked to zero (same algorithm as gt_trace.hpp)."""
    h = FNV_OFFSET
    start = base - USER_RAM
    for i in range(start, start + size):
        addr = USER_RAM + i
        b = 0 if STUB_MASK_LO <= addr < STUB_MASK_HI else ram[i]
        h = _fnv_update(h, b)
    return "%016x" % h


def state_hashes(ram: bytes) -> dict:
    return {
        "ram_hash": hash_masked(ram, USER_RAM, USER_RAM_SIZE),
        "data_hash": hash_masked(ram, DATA_HASH_BASE, DATA_HASH_SIZE),
    }


STRING_SEP = "\x1e"
ARG_REGS = ("a0", "a1", "a2", "a3")


def stop_condition_matches(condition, v0):
    """Evaluate the simple `v0 == 0x...` stop conditions used by segments."""
    m = re.match(r"^\s*v0\s*==\s*(0x[0-9a-fA-F]+|\d+)\s*$", condition or "")
    return bool(m) and v0 == int(m.group(1), 0)


def stub_log_format(name, string_args):
    """Breakpoint logFormat; appends entry-time string args for stub string args."""
    fields = "S {threadid} {usec} {ra} {a0} {a1} {a2} {a3}"
    for idx in string_args.get(name, []):
        if 0 <= idx < 4:
            fields += STRING_SEP + "{" + ARG_REGS[idx] + ":s}"
    return fields


def parse_stub_entry(payload, arg_indices):
    """Parse the S log payload: fixed hex fields, then one string per SEP."""
    parts = payload.split(STRING_SEP)
    tok = parts[0].split()
    if len(tok) < 7:
        return None
    tid = int(tok[0], 16)
    usec = int(tok[1], 16)
    ra = int(tok[2], 16)
    args = [int(x, 16) for x in tok[3:7]]
    strs = {}
    for j, idx in enumerate(arg_indices):
        if j + 1 >= len(parts):
            break
        if 0 <= idx < 4:
            addr = args[idx]
            if addr != 0 and USER_RAM <= addr < USER_RAM + USER_RAM_SIZE:
                strs[str(idx)] = parts[j + 1]
    return tid, usec, ra, args, strs


class Capture:
    def __init__(self, port=40130, load_state=None):
        self.rows, self.by_stub = load_imports()
        self.by_ra = scan_call_sites(self.rows)
        self.string_args = json.loads((ROOT / "tools" / "trace" / "string_args.json").read_text())
        pp.SESSION = ROOT / "work" / "trace" / "session.json"
        pp.LOG = ROOT / "work" / "trace" / "ppsspp.log"
        pp.stop_session()
        self.proc, self.ctl, ver, st = pp.launch(gui=False, port=port, extra_args=("-l",))
        self.skip = set(json.loads((ROOT / "tools" / "trace" / "masks.json").read_text()).get("ignore_calls", []))
        self.pending = {}
        self.calls = []
        self.entries = []
        self.mode = None
        self.last_step = None
        self.stopping_ra = None
        self.start_state = None
        self.stop_match = None
        self.stop_seen = False
        for ch in self.ctl.call("log.channels.list")["channels"]:
            if ch["name"] != "JIT":
                self.ctl.call("log.channel.set", channel=ch["name"], level="error", enabled=False)
        if load_state:
            self.ctl.load_state(load_state)

    def _add_stub_bps(self):
        # Even timing/polling calls listed in masks.ignore_calls stay in the
        # trace as markers; diff_trace drops them from comparison when asked.
        for stub_ram in sorted(self.by_stub):
            rec = self.by_stub[stub_ram]
            log_fmt = stub_log_format(rec["name"], self.string_args)
            self.ctl.call("cpu.breakpoint.add", address=stub_ram, log=True, enabled=False,
                          logFormat=log_fmt)

    def arm_entries(self, stopping_ra=None, stop_match=None):
        """Pass A: record stub entries and the callers' return addresses (ra)."""
        self.stopping_ra = stopping_ra
        self.mode = "entries"
        self.entries = []
        self.ctl.drain()
        self._add_stub_bps()
        for ra in sorted(self.by_ra):
            rec = self.by_ra[ra]
            stop = ra == stopping_ra
            cond = None
            if stop_match and rec["name"] == stop_match[0]:
                stop = True
                cond = stop_match[1]
            if not stop:
                continue
            params = {"address": ra, "log": True, "enabled": True,
                      "logFormat": "R {threadid} {usec} {v0}"}
            if cond:
                params["condition"] = cond
            self.ctl.call("cpu.breakpoint.add", **params)
        self.ctl.drain()

    def arm_calls(self, ret_ras, stopping_ra=None, stop_match=None, stop_ras=()):
        """Pass B: stub entries plus return-address breakpoints for every ra seen in A."""
        self.stopping_ra = stopping_ra
        self.mode = "calls"
        self.calls = []
        self.pending = {}
        self.stop_match = stop_match
        self.stop_seen = False
        self.ctl.drain()
        self._add_stub_bps()
        stop_ras = set(stop_ras or ())
        ras = set(ret_ras)
        if stopping_ra is not None:
            ras.add(stopping_ra)
        ras |= stop_ras
        for ra in sorted(ras):
            stop = ra == stopping_ra or ra in stop_ras
            params = {"address": ra, "log": True, "enabled": stop,
                      "logFormat": "R {threadid} {usec} {v0}"}
            # A breakpoint condition suppresses logging on non-matching hits,
            # so stop_match calls are paired here and paused/resumed by Python
            # instead of gating the log breakpoint on v0.
            self.ctl.call("cpu.breakpoint.add", **params)
        self.ctl.drain()

    def _handle(self, m):
        ev = m.get("event")
        if ev == "log":
            if m.get("channel") != "JIT":
                return
            mm = re.match(r"^BKP PC=([0-9a-fA-F]+):\s+(S|R)\s+(.*)$", m.get("message", "").strip())
            if not mm:
                return
            pc = int(mm.group(1), 16)
            kind = mm.group(2)
            payload = mm.group(3)
            if kind == "S":
                rec = self.by_stub.get(pc)
                if rec is None:
                    return
                parsed = parse_stub_entry(payload, self.string_args.get(rec["name"], []))
                if parsed is None:
                    return
                tid, usec, ra, args, strs = parsed
                entry = {
                    "ra": ra, "usec": usec, "args": args,
                    "lib": rec["lib"], "nid": rec["nid_hex"], "name": rec["name"],
                    "strs": strs,
                }
                if self.mode == "entries":
                    self.entries.append(entry)
                else:
                    self.pending.setdefault(tid, []).append(entry)
            elif kind == "R":
                tok = payload.split()
                if len(tok) < 3 or self.mode != "calls":
                    return
                tid = int(tok[0], 16)
                usec = int(tok[1], 16)
                v0 = int(tok[2], 16)
                stack = self.pending.get(tid)
                if not stack:
                    return
                entry = None
                if stack[-1]["ra"] == pc:
                    entry = stack.pop()
                else:
                    for i in range(len(stack) - 1, -1, -1):
                        if stack[i]["ra"] == pc:
                            entry = stack.pop(i)
                            break
                if entry is None:
                    return
                self.calls.append({
                    "type": "call", "t_us": usec, "thread": tid,
                    "thread_name": None, "lib": entry["lib"],
                    "nid": entry["nid"], "name": entry["name"],
                    "args": entry["args"], "strs": dict(entry.get("strs", {})), "ret": v0,
                })
                if (self.stop_match and entry["name"] == self.stop_match[0]
                        and stop_condition_matches(self.stop_match[1], v0)):
                    self.stop_seen = True
        elif ev == "cpu.stepping":
            self.last_step = m

    def pump(self, rel_us, timeout=120.0):
        self.ctl.drain()
        for m in self.ctl.pending:
            self._handle(m)
        self.ctl.pending.clear()
        end = time.time() + timeout
        self.ctl.ws.send_json({"event": "cpu.runUntilTime", "relativeUs": int(rel_us)})
        while True:
            while True:
                self.ctl.ws.sock.settimeout(max(0.1, end - time.time()))
                m = self.ctl.ws.recv_json()
                ev = m.get("event")
                self._handle(m)
                if ev == "cpu.stepping":
                    break
            old_timeout = self.ctl.ws.sock.gettimeout()
            # log and cpu.stepping are separate broadcasts; keep listening long
            # enough for the log line that explains a paused breakpoint.
            drain_until = time.time() + (0.5 if self.mode == "calls" else 0.05)
            while time.time() < drain_until:
                self.ctl.ws.sock.settimeout(0.05)
                try:
                    extra = self.ctl.ws.recv_json()
                except (BlockingIOError, socket.timeout, TimeoutError):
                    continue
                self._handle(extra)
                if self.mode == "calls" and self.stop_match and self.stop_seen:
                    break
            self.ctl.ws.sock.settimeout(old_timeout)
            if self.mode == "entries" or not self.stop_match or self.stop_seen:
                return m
            # A paused non-target return breakpoint: resume and wait for the
            # next stepping event (the original runUntilTime is over).
            self.ctl.ws.send_json({"event": "cpu.resume"})

    def read_ram(self):
        return pp.read_range(self.ctl, USER_RAM, USER_RAM_SIZE)

    def live_thread_names(self):
        names = {}
        try:
            r = self.ctl.call("hle.thread.list")
            for th in r.get("threads", []):
                names[int(th["id"])] = th.get("name")
        except Exception:
            pass
        return names

    def close(self):
        try:
            pp.stop_session()
        except Exception:
            pass


def read_cstr(ram, addr, cap=256):
    if addr < USER_RAM or addr >= USER_RAM + len(ram):
        return None
    off = addr - USER_RAM
    raw = ram[off:off + cap]
    end = raw.find(b"\0")
    if end >= 0:
        raw = raw[:end]
    return raw.decode("latin-1")


def finalize(calls, ram, live_names, string_args):
    # String args were captured at the stub entry breakpoint (entry["strs"]);
    # never read them from the end-of-capture RAM (stack buffers are reused).
    for c in calls:
        c.setdefault("strs", {})
    names = {int(k): v for k, v in live_names.items() if v}
    for c in calls:
        if c["name"] == "sceKernelCreateThread" and c.get("ret") is not None:
            nm = c["strs"].get("0")
            if nm and all(32 <= ord(ch) < 127 for ch in nm) and c["ret"] not in names:
                names[c["ret"]] = nm
    for c in calls:
        c["thread_name"] = names.get(c["thread"])
    return calls


def make_state(name, seq, ram, pc, t_us, thread=-1, thread_name=None):
    return {
        "type": "state", "seq": seq, "name": name, "t_us": t_us,
        "thread": thread, "thread_name": thread_name, "pc": pc,
        "hashes": state_hashes(ram),
    }


def write_trace(path, producer_version, segment, calls, states):
    Path(path).parent.mkdir(parents=True, exist_ok=True)
    started = time.strftime("%Y-%m-%dT%H:%M:%SZ", time.gmtime())
    header = {"type": "header", "format": "gt-hle-trace", "version": 1,
              "producer": "ppsspp", "producer_version": producer_version,
              "game": "UCES01245", "game_version": "2.00",
              "segment": segment, "clock_hz": 333000000,
              "started_utc": started}
    by_seq = {}
    for s in states:
        by_seq.setdefault(s["seq"], []).append(s)
    with open(path, "w", encoding="utf-8") as f:
        f.write(json.dumps(header, separators=(",", ":"), ensure_ascii=True) + "\n")
        for s in by_seq.get(0, []):
            f.write(json.dumps(s, separators=(",", ":"), ensure_ascii=True) + "\n")
        for i, c in enumerate(calls):
            c["type"] = "call"
            c["seq"] = i
            f.write(json.dumps(c, separators=(",", ":"), ensure_ascii=True) + "\n")
            for s in by_seq.get(i + 1, []):
                f.write(json.dumps(s, separators=(",", ":"), ensure_ascii=True) + "\n")
    return len(calls)


FIRST_GE_RA = 0x08b5a434
TITLE_STATE = "ppsspp/states/title.ppst"


def run_segment(cap, seg, duration, timeout):
    if seg == "title_to_menu":
        cap.ctl.buttons_send({"start": True})
        cap.pump(150000, timeout=timeout)
        cap.ctl.buttons_send({"start": False})
        cap.pump(duration - 150000, timeout=timeout)
    else:
        cap.pump(duration, timeout=timeout)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--segment", required=True, choices=["boot_to_first_ge", "boot_to_first_reads", "boot_to_title", "title_to_menu"])
    ap.add_argument("--port", type=int, default=40130)
    ap.add_argument("--out", default=None)
    ap.add_argument("--from-state", default=None)
    ap.add_argument("--duration-us", type=int, default=None)
    args = ap.parse_args()
    seg = args.segment
    load_state = None
    start_state = "entry"
    stop_ra = None
    stop_match = None
    duration = args.duration_us
    end_state = seg
    if seg == "boot_to_first_ge":
        stop_ra = FIRST_GE_RA
        duration = duration or 300000
        end_state = "first_ge"
    elif seg == "boot_to_first_reads":
        stop_match = ("sceIoRead", "v0 == 0x276")
        duration = duration or 300000
        end_state = "first_reads"
    elif seg == "boot_to_title":
        duration = duration or 147000000
        end_state = "title"
    elif seg == "title_to_menu":
        load_state = args.from_state or TITLE_STATE
        start_state = "title"
        end_state = "menu"
        duration = duration or 21200000
    out = args.out or str(ROOT / "work" / "trace" / f"{seg}__ppsspp.jsonl")
    string_args = json.loads((ROOT / "tools" / "trace" / "string_args.json").read_text())
    state_path = str(ROOT / load_state) if load_state else None
    timeout = 1800
    cap = Capture(port=args.port, load_state=state_path)
    try:
        status0 = cap.ctl.cpu_status()
        ram0 = cap.read_ram()
        states = [make_state(start_state, 0, ram0, status0.get("pc", 0), int(status0.get("us", 0)))]
        cap.arm_entries(stopping_ra=stop_ra, stop_match=stop_match)
        run_segment(cap, seg, duration, timeout)
        entries = list(cap.entries)
    finally:
        cap.close()
    ret_ras = {e["ra"] for e in entries}
    stop_ras = set()
    if stop_match:
        stop_ras = {e["ra"] for e in entries if e["name"] == stop_match[0]}
    cap = Capture(port=args.port, load_state=state_path)
    try:
        cap.arm_calls(ret_ras, stopping_ra=stop_ra, stop_match=stop_match, stop_ras=stop_ras)
        run_segment(cap, seg, duration, timeout)
        ram = cap.read_ram()
        status = cap.ctl.cpu_status()
        calls = finalize(cap.calls, ram, cap.live_thread_names(), string_args)
        states.append(make_state(end_state, len(calls), ram, status.get("pc", 0), int(status.get("us", 0))))
        n = write_trace(out, "v2.0", seg, calls, states)
        print(f"wrote {out}: {n} calls (entries {len(entries)}, return sites {len(ret_ras)})")
    finally:
        cap.close()


if __name__ == "__main__":
    main()
