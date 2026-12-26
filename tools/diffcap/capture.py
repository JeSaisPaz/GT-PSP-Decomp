#!/usr/bin/env python3
"""Capture PPSSPP entry contexts for rewritten functions (route-driven).

Own PPSSPP instance: port 40120, work/diffcap/session.json, work/diffcap/ppsspp.log.
Contexts: work/diff/ctx_ppsspp/<elf_va8>/<seq>.bin, GTDCTX01 page diffs against
work/diff/ctx_ppsspp/_base.z (GTDBASE1).
"""
import argparse, glob, hashlib, json, re, struct, sys, time, zlib
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools" / "ppsspp"))
import ppsspp_ctl as pp

LOAD = 0x08804000
USER_RAM = 0x08800000
RAM_BASE = 0x08000000
RAM_SIZE = 32 * 1024 * 1024
VRAM_BASE = 0x04000000
VRAM_SIZE = 2 * 1024 * 1024
PAGE = 4096
OUT_DIR = ROOT / "work" / "diff" / "ctx_ppsspp"
PORT = 40123
WORK = ROOT / "work" / "diffcap4"


def collect_targets():
    """runtime_va -> (elf_va, name, source). Address from GT PSP EBOOT header."""
    targets = {}
    for f in sorted(glob.glob(str(ROOT / "rewrite" / "*" / "*.c"))):
        text = Path(f).read_text(encoding="utf-8", errors="ignore")
        m = re.search(r"GT\s+PSP\s+EBOOT\s+(?:0x)?([0-9a-fA-F]{8})", text)
        if not m:
            m = re.search(r"\bEBOOT\s+(?:0x)?([0-9a-fA-F]{8})", text)
        if not m:
            m = re.search(r"^\s*/\*\s*(?:[^0-9*]*)?0x([0-9a-fA-F]{8})", text, re.M)
        elf_va = None
        if m:
            elf_va = int(m.group(1), 16)
        if elf_va is None:
            # fall back to header function alias (#define name FUN_<hex8>)
            name = Path(f).stem
            for h in Path(f).parent.glob("*.h"):
                ht = h.read_text(encoding="utf-8", errors="ignore")
                am = re.search(rf"#define\s+{re.escape(name)}\s+(?:FUN_)?([0-9a-fA-F]{{8}})", ht)
                if am:
                    elf_va = int(am.group(1), 16)
                    break
        if elf_va is None:
            continue
        runtime_va = elf_va + LOAD
        targets.setdefault(runtime_va, (elf_va, Path(f).stem, f))
    return targets


def pack_header(elf_va, gpr, hi, lo, pc, fpr, vfpu, vfpu_ctrl, fcr31, thread_uid, thread_name):
    hdr = struct.pack("<8sII32I4I32I128I16II64s",
                      b"GTDCTX01", elf_va, 1,
                      *gpr, hi, lo, pc, fcr31,
                      *fpr, *vfpu, *vfpu_ctrl,
                      thread_uid, thread_name.encode("utf-8", "replace")[:63].ljust(64, b"\0"))
    assert len(hdr) == 932, len(hdr)
    return hdr


def parse_regs(resp):
    cats = resp.get("categories", [])
    gpr = [0] * 32
    fpr = [0] * 32
    vfpu = [0] * 128
    hi = lo = pc = 0
    byname = {}
    for c in cats:
        names = c.get("registerNames", [])
        vals = c.get("uintValues", [])
        byname[c.get("name")] = dict(zip(names, vals))
        if c.get("name") == "GPR":
            for n, v in zip(names, vals):
                if n in ("pc",):
                    pc = v & 0xFFFFFFFF
                elif n == "hi":
                    hi = v & 0xFFFFFFFF
                elif n == "lo":
                    lo = v & 0xFFFFFFFF
                else:
                    idx = GPR_INDEX.get(n)
                    if idx is not None:
                        gpr[idx] = v & 0xFFFFFFFF
        elif c.get("name") == "FPU":
            for i in range(32):
                fpr[i] = byname[c.get("name")].get(f"f{i}", 0) & 0xFFFFFFFF
        elif c.get("name") == "VFPU":
            for name, v in zip(names, vals):
                m = re.match(r"S(\d)(\d)(\d)$", name)
                if m:
                    dm, dy, dx = int(m.group(1)), int(m.group(2)), int(m.group(3))
                    idx = dm * 16 + dy * 4 + dx
                    if 0 <= idx < 128:
                        vfpu[idx] = v & 0xFFFFFFFF
    return gpr, hi, lo, pc, fpr, vfpu


GPR_INDEX = {n: i for i, n in enumerate(
    ["zero", "at", "v0", "v1", "a0", "a1", "a2", "a3",
     "t0", "t1", "t2", "t3", "t4", "t5", "t6", "t7",
     "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7",
     "t8", "t9", "k0", "k1", "gp", "sp", "fp", "ra"])}

VFPU_CTRL_DEFAULT = [
    0x000000E4, 0x000000E4, 0, 0x3F, 0, 0, 0, 0x7772CEAB,
    0x3F800001, 0x3F800002, 0x3F800004, 0x3F800008,
    0x3F800000, 0x3F800000, 0x3F800000, 0x3F800000,
]


class Capturer:
    def __init__(self, route, resume=False):
        self.route = route
        self.resume = resume
        self.targets = collect_targets()
        self.tuple_seen = {}
        self.count = {}
        self.bp_enabled = {}
        self.base_ram = None
        self.base_vram = None
        self.limit = 1 if (resume or route == "boot_to_menu") else 8
        self.stats = {"hits": 0, "saved": 0, "dupes": 0, "skipped": 0}
        pp.SESSION = WORK / "session.json"
        pp.LOG = WORK / "ppsspp.log"
        pp.stop_session()
        self.proc, self.ctl, ver, st = pp.launch(gui=False, port=PORT)
        # ignore log broadcasts / reduce file log noise
        try:
            for ch in self.ctl.call("log.channels.list")["channels"]:
                try:
                    self.ctl.call("log.channel.set", channel=ch["name"], level="error", enabled=False)
                except Exception:
                    pass
        except Exception:
            pass

    def load_state(self, path):
        self.ctl.load_state(str(path))
        deadline = time.time() + 10
        last = None
        while time.time() < deadline:
            st = self.ctl.cpu_status()
            if st.get("stepping") and st.get("us", 0) > 0:
                if last is not None and last == st.get("us"):
                    break
                last = st.get("us")
            time.sleep(0.03)
        return self.ctl.cpu_status()

    def read_ram(self):
        return pp.read_range(self.ctl, USER_RAM, 0x01800000)

    def read_vram(self):
        return pp.read_range(self.ctl, VRAM_BASE, VRAM_SIZE)

    def make_ram_image(self, user_ram):
        # PPSSPP user RAM 0x08800000 -> runner kRamBase 0x08000000 offset 0x800000
        return b"\0" * (USER_RAM - RAM_BASE) + user_ram

    def ensure_baseline(self):
        base_path = OUT_DIR / "_base.z"
        if base_path.exists():
            raw = zlib.decompress(base_path.read_bytes()[8:])
            self.base_ram = raw[:RAM_SIZE]
            self.base_vram = raw[RAM_SIZE:]
            return
        user = self.read_ram()
        vram = self.read_vram()
        self.base_ram = self.make_ram_image(user)
        self.base_vram = vram
        OUT_DIR.mkdir(parents=True, exist_ok=True)
        raw = self.base_ram + self.base_vram
        base_path.write_bytes(b"GTDBASE1" + zlib.compress(raw, 6))

    def arm_all(self):
        if self.resume:
            tsv = OUT_DIR / "capture.tsv"
            if tsv.exists():
                for line in tsv.read_text().splitlines():
                    parts = line.split("\t")
                    if len(parts) < 6:
                        continue
                    elf_va = int(parts[1], 16)
                    va = elf_va + LOAD
                    seq = int(parts[2])
                    self.count[va] = max(self.count.get(va, 0), seq + 1)
                    a = [int(x, 16) for x in parts[4].split(":")]
                    seen = self.tuple_seen.setdefault(va, [])
                    if tuple(a) not in seen:
                        seen.append(tuple(a))
        for va in sorted(self.targets):
            enabled = not (self.resume and self.count.get(va, 0) > 0)
            self.ctl.bp_add(va, log=False, enabled=enabled)
            if not enabled:
                # disable condition-free so it never halts
                self.ctl.call("cpu.breakpoint.update", address=va, enabled=False)
            self.bp_enabled[va] = enabled

    def update_bp(self, va, args_list, enabled=True):
        parts = []
        for t in args_list:
            parts.append("(a0!=0x%08x || a1!=0x%08x || a2!=0x%08x || a3!=0x%08x)" %
                         (t[0], t[1], t[2], t[3]))
        cond = " && ".join(parts) if parts else None
        params = {"address": va, "enabled": enabled, "log": False}
        if cond:
            params["condition"] = cond
        self.ctl.call("cpu.breakpoint.update", **params)
        self.bp_enabled[va] = enabled

    def capture_hit(self, va):
        elf_va, name, src = self.targets[va]
        self.stats["hits"] += 1
        try:
            st = self.ctl.cpu_status()
            allr = self.ctl.all_regs()
            gpr, hi, lo, pc, fpr, vfpu = parse_regs(allr)
            if not pc:
                pc = self.ctl.get_reg("pc").get("uintValue", 0)
            fcr31 = 0
            try:
                r = self.ctl.call("cpu.getReg", name="fcr31")
                fcr31 = int(r.get("uintValue", 0)) & 0xFFFFFFFF
            except Exception:
                pass
            tid = -1
            tname = ""
            try:
                for th in self.ctl.call("hle.thread.list").get("threads", []):
                    if th.get("isCurrent"):
                        tid = int(th.get("id", -1))
                        tname = th.get("name") or ""
                        break
            except Exception:
                pass
            user_ram = self.read_ram()
            vram = self.read_vram()
        except Exception as e:
            print(f"[capture] hit read failed {va:08x}: {e}", file=sys.stderr)
            return False
        ram_img = self.make_ram_image(user_ram)
        args = tuple(gpr[4:8])
        # page diff against baseline
        pages = []
        hasher = hashlib.sha256()
        hasher.update(struct.pack("<4I", *args))
        for region, cur, base, npages in ((0, ram_img, self.base_ram, RAM_SIZE // PAGE),
                                          (1, vram, self.base_vram, VRAM_SIZE // PAGE)):
            for i in range(npages):
                off = i * PAGE
                block = cur[off:off + PAGE]
                if block != base[off:off + PAGE]:
                    hasher.update(struct.pack("<II", region, i))
                    hasher.update(block)
                    pages.append((region, i, block))
        h = hasher.hexdigest()
        seq = self.count.get(va, 0)
        seen = self.tuple_seen.setdefault(va, [])
        if args in seen:
            self.stats["dupes"] += 1
            return False
        seen.append(args)
        # even if hash somehow duplicates, keep distinct by args
        header = pack_header(elf_va, gpr, hi, lo, pc, fpr, vfpu, VFPU_CTRL_DEFAULT,
                             fcr31, tid, tname)
        payload = bytearray(header)
        payload += struct.pack("<I", len(pages))
        for region, idx, block in pages:
            payload += struct.pack("<II", region, idx) + block
        out_dir = OUT_DIR / f"{elf_va:08x}"
        out_dir.mkdir(parents=True, exist_ok=True)
        path = out_dir / f"{seq}.bin"
        path.write_bytes(b"GTDCTX01" + zlib.compress(bytes(payload), 6))
        self.count[va] = seq + 1
        self.stats["saved"] += 1
        with (OUT_DIR / "capture.tsv").open("a") as f:
            f.write("\t".join([self.route, f"{elf_va:08x}", str(seq), str(len(pages)),
                               f"{args[0]:08x}:{args[1]:08x}:{args[2]:08x}:{args[3]:08x}",
                               h[:16], f"work/diff/ctx_ppsspp/{elf_va:08x}/{seq}.bin"]) + "\n")
        if len(seen) >= self.limit:
            self.update_bp(va, seen, enabled=False)
        else:
            self.update_bp(va, seen, enabled=True)
        return True

    def raw_run(self, rel_us):
        """Run relative emulated us; return on cpu.stepping. Returns (event, status)."""
        ws = self.ctl.ws
        ws.send_json({"event": "cpu.runUntilTime", "relativeUs": int(rel_us)})
        while True:
            m = ws.recv_json()
            ev = m.get("event")
            if ev == "cpu.stepping":
                return m

    def advance(self, rel_us):
        """Advance emulated time, handling halt breakpoints on rewrite entries."""
        if rel_us <= 0:
            return
        st = self.ctl.cpu_status()
        target = int(st.get("us", 0)) + int(rel_us)
        handled = 0
        while True:
            cur = int(self.ctl.cpu_status().get("us", 0))
            rem = target - cur
            if rem <= 0:
                break
            self.raw_run(rem)
            st = self.ctl.cpu_status()
            pc = int(st.get("pc", 0))
            cur = int(st.get("us", 0))
            if pc in self.targets and self.bp_enabled.get(pc) and cur < target:
                self.capture_hit(pc)
                handled += 1
                if handled > 20000:
                    print("[capture] hit cap reached", file=sys.stderr)
                    break
                continue
            if cur >= target - 50 or pc not in self.targets or not self.bp_enabled.get(pc):
                # either target reached, or a halt breakpoint that was disabled during update
                if pc in self.targets and cur < target and not self.bp_enabled.get(pc):
                    # disabled breakpoint still stopped? resume by running a little
                    continue
                break

    def tap(self, button, ms=120, settle_us=300000):
        self.ctl.buttons_send({button: True})
        self.advance(int(ms * 1000))
        self.ctl.buttons_send({button: False})
        self.advance(16667)
        self.advance(settle_us)

    def close(self):
        try:
            pp.stop_session()
        except Exception:
            pass


def route_title_to_menu(cap):
    cap.load_state(ROOT / "ppsspp" / "states" / "title.ppst")
    cap.ensure_baseline()
    cap.arm_all()
    cap.ctl.buttons_send({"start": True})
    cap.advance(150000)
    cap.ctl.buttons_send({"start": False})
    cap.advance(21200000)
    try:
        cap.ctl.screenshot(str(WORK / "route_title_to_menu.png"))
    except Exception:
        pass


def route_garage(cap):
    cap.load_state(ROOT / "ppsspp" / "states" / "menu.ppst")
    cap.ensure_baseline()
    cap.arm_all()
    cap.tap("cross", 120, 1500000)   # main menu GT shield -> Single Player hub
    cap.tap("right", 120, 400000)    # left panel (Mode Selection) -> middle panel (Car Selection)
    cap.tap("cross", 120, 1200000)   # Car Selection / garage list
    try:
        cap.ctl.screenshot(str(WORK / "route_garage.png"))
    except Exception:
        pass
    cap.tap("cross", 120, 1200000)   # view selected car (Car Settings)
    try:
        cap.ctl.screenshot(str(WORK / "route_garage_view.png"))
    except Exception:
        pass
    # deeper: change a setting (TCS) and browse the tunable list
    cap.tap("up", 120, 400000)
    cap.tap("cross", 120, 400000)
    cap.tap("left", 120, 400000)
    cap.tap("cross", 120, 400000)
    cap.tap("up", 120, 300000)
    cap.tap("up", 120, 300000)
    cap.tap("up", 120, 300000)
    cap.tap("left", 120, 300000)
    cap.tap("cross", 120, 300000)
    try:
        cap.ctl.screenshot(str(WORK / "route_garage_settings.png"))
    except Exception:
        pass


def route_dealer(cap):
    cap.load_state(ROOT / "ppsspp" / "states" / "menu.ppst")
    cap.ensure_baseline()
    cap.arm_all()
    cap.tap("right", 120, 300000)    # shield -> Ad Hoc icon
    cap.tap("right", 120, 300000)    # -> Car Dealerships icon
    cap.tap("cross", 120, 1500000)   # Car Dealerships screen
    try:
        cap.ctl.screenshot(str(WORK / "route_dealer.png"))
    except Exception:
        pass
    cap.tap("cross", 120, 1000000)   # manufacturer -> model grid
    try:
        cap.ctl.screenshot(str(WORK / "route_dealer_models.png"))
    except Exception:
        pass
    cap.tap("cross", 120, 1000000)   # model -> detail / buy
    cap.tap("cross", 120, 800000)    # Buy confirm
    cap.tap("cross", 120, 800000)    # favourites/confirm
    cap.tap("cross", 120, 800000)
    cap.tap("down", 120, 300000)
    cap.tap("cross", 120, 1500000)   # complete purchase
    try:
        cap.ctl.screenshot(str(WORK / "route_dealer_bought.png"))
    except Exception:
        pass


def route_race(cap):
    grid = ROOT / "work" / "diffcap" / "states" / "grid.ppst"
    cap.load_state(grid)
    cap.ensure_baseline()
    cap.arm_all()
    cap.tap("cross", 120, 500000)    # Starting Grid Start -> race loading
    cap.advance(9000000)             # load + grid countdown
    cap.ctl.buttons_send({"cross": True})  # accelerate
    cap.advance(12000000)            # first laps / driving
    cap.ctl.buttons_send({"cross": False})
    try:
        cap.ctl.screenshot(str(WORK / "route_race.png"))
    except Exception:
        pass


def route_race_results(cap):
    """Driving Park from grid_dp.ppst: minimap-feedback two-lap drive to the results screen."""
    import race_controller
    out = WORK / "race_results"
    out.mkdir(parents=True, exist_ok=True)
    with (WORK / "race_results.log").open("w") as log:
        stats = race_controller.drive(cap, out, log=log)
    print(json.dumps({"race_results": stats}), flush=True)


def route_boot_to_menu(cap):
    """Cold boot from the disc: load game data at boot, reach main menu, auto-save."""
    cap.ensure_baseline()
    cap.arm_all()
    for rel in (20_000_000,):
        cap.advance(rel)              # boot -> save-data notice
    cap.tap("start", 120, 1500000)
    cap.advance(8_000_000)            # intro / title
    cap.tap("start", 120, 700000)
    cap.advance(4_000_000)
    cap.advance(5_000_000)
    cap.advance(8_000_000)            # -> main menu (auto-save)
    try:
        cap.ctl.screenshot(str(WORK / "route_boot_to_menu.png"))
    except Exception:
        pass


def main():
    ap = argparse.ArgumentParser()
    routes = ["title_to_menu", "garage", "dealer", "race", "race_results", "boot_to_menu"]
    ap.add_argument("--route", default="title_to_menu",
                    choices=routes + ["all"])
    ap.add_argument("--resume", action="store_true")
    args = ap.parse_args()
    OUT_DIR.mkdir(parents=True, exist_ok=True)
    WORK.mkdir(parents=True, exist_ok=True)
    for route in (routes if args.route == "all" else [args.route]):
        if args.route == "all" and route == "race_results":
            continue  # race-to-results steering controller is opt-in; skipped until resume cycles are done
        cap = Capturer(route, resume=args.resume)
        try:
            if route == "title_to_menu":
                route_title_to_menu(cap)
            elif route == "garage":
                route_garage(cap)
            elif route == "dealer":
                route_dealer(cap)
            elif route == "race":
                route_race(cap)
            elif route == "race_results":
                route_race_results(cap)
            elif route == "boot_to_menu":
                route_boot_to_menu(cap)
            print(json.dumps({"route": route, **cap.stats,
                              "functions": len(cap.count),
                              "contexts": sum(cap.count.values())}))
        finally:
            cap.close()


if __name__ == "__main__":
    main()
