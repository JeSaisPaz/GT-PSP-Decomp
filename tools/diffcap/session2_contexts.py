#!/usr/bin/env python3
"""Capture new function-entry contexts from a second session by replaying a short
window after each saved state, with halting first-hit breakpoints on rewrite targets
that currently have zero contexts in work/diff/ctx_ppsspp/capture.tsv."""
import argparse, base64, collections, hashlib, json, math, shutil, struct, sys, time, zlib
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools" / "ppsspp"))
sys.path.insert(0, str(ROOT / "tools" / "diffcap"))
import ppsspp_ctl as pp
import capture as capmod
import analyze_capture as A

def log(m): print(f"[{time.strftime('%H:%M:%S')}] {m}", flush=True)

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--session-dir", required=True)
    ap.add_argument("--port", type=int, default=40165)
    ap.add_argument("--budget", type=int, default=300)
    ap.add_argument("--window-us", type=int, default=2_000_000)
    ap.add_argument("--only-manual", action="store_true")
    ap.add_argument("--per-state-budget", type=int, default=0)
    args = ap.parse_args()
    A.SESS = Path(args.session_dir).resolve(); A.AN = A.SESS / "analysis"; A.INDEX = A.SESS / "index"
    A.FRAMES = A.SESS / "frames"; A.COV = A.SESS / "coverage"; A.COV.mkdir(parents=True, exist_ok=True)
    states, summ = A.load_session()
    idx = {}
    ip = A.INDEX / "states_index.jsonl"
    if ip.exists():
        for l in ip.read_text().splitlines():
            if l.strip():
                r = json.loads(l); idx[r["name"]] = r
    order = sorted(states, key=lambda s: (s.get("us_after") or s.get("us_before") or 0))
    if args.only_manual:
        order = [s for s in order if s.get("manual")]
    if not order: raise SystemExit("no states selected")
    per_state_budget = args.per_state_budget
    if per_state_budget == 0 and args.only_manual:
        per_state_budget = max(1, int(math.ceil(args.budget / len(order))))
    route = A.SESS.name
    start_st = order[0]
    ms = A.prepare_memstick(A.get_state_savedata(start_st, states))
    targets = capmod.collect_targets()
    base_ram, base_vram = A.load_base()
    ctx_counts = collections.Counter(); seen_seq = {}
    tsv_path = A.CTX_DIR / "capture.tsv"
    for line in tsv_path.read_text().splitlines():
        p = line.split("\t")
        if len(p) >= 3:
            try:
                key = p[1]; ctx_counts[key] += 1
                seen_seq[key] = max(seen_seq.get(key, 0), int(p[2]) + 1)
            except Exception: pass
    # arm targets without existing contexts
    missing = [va for va in sorted(targets) if ctx_counts[f"{targets[va][0]:08x}"] == 0]
    log(f"states={len(order)} targets={len(targets)} missing_ctx={len(missing)} budget={args.budget} window={args.window_us/1e6}s")
    recs = A.parse_inputs_file(A.SESS / "inputs.replay")
    # each record: (ts, act, 17-byte bytes); keep index order
    proc, ctl, lf = A.launch_headless(args.port, ms, "session2_contexts.log")
    written = 0; written_state = 0; covered = set(); armed = set()
    try:
        for ch in ctl.call("log.channels.list")["channels"]:
            try: ctl.call("log.channel.set", channel=ch["name"], level="error", enabled=False)
            except Exception: pass
        try: ctl.call("broadcast.config.set", disallowed={"logger": True, "game": True, "input": True})
        except Exception: pass
        t0 = time.time()
        for i, va in enumerate(missing):
            try:
                ctl.call("cpu.breakpoint.add", address=va, log=False, enabled=True, timeout=10); armed.add(va)
            except Exception as e:
                log(f"add fail {va:08x}: {e}")
            if armed and len(armed) % 4000 == 0: log(f"  armed {len(armed)} ({time.time()-t0:.0f}s)")
        log(f"armed {len(armed)} halting bps in {time.time()-t0:.1f}s")

        def capture_context(va):
            nonlocal written, written_state
            elf_va, name, src = targets[va]
            key = f"{elf_va:08x}"
            if ctx_counts[key] > 0 or written >= args.budget or written_state >= per_state_budget: return False
            allr = ctl.all_regs()
            gpr, hi, lo, pc, fpr, vfpu = capmod.parse_regs(allr)
            try: fcr31 = int(ctl.call("cpu.getReg", name="fcr31").get("uintValue", 0)) & 0xFFFFFFFF
            except Exception: fcr31 = 0
            tid = -1; tname = ""
            try:
                for th in ctl.call("hle.thread.list", timeout=15).get("threads", []):
                    if th.get("isCurrent"):
                        tid = int(th.get("id", -1)); tname = th.get("name") or ""; break
            except Exception: pass
            user_ram = pp.read_range(ctl, A.USER_RAM, 0x01800000, chunk=0x400000)
            vram = pp.read_range(ctl, A.VRAM_BASE, A.VRAM_SIZE, chunk=0x200000)
            ram_img = b"\0" * (A.USER_RAM - 0x08000000) + user_ram
            pages = []; hasher = hashlib.sha256(); args4 = tuple(gpr[4:8])
            hasher.update(struct.pack("<4I", *args4))
            for region, cur, base, npages in ((0, ram_img, base_ram, A.RAM_SIZE // A.PAGE),
                                              (1, vram, base_vram, A.VRAM_SIZE // A.PAGE)):
                for i in range(npages):
                    off = i * A.PAGE; block = cur[off:off + A.PAGE]
                    if block != base[off:off + A.PAGE]:
                        hasher.update(struct.pack("<II", region, i)); hasher.update(block); pages.append((region, i, block))
            h = hasher.hexdigest()
            seq = seen_seq.get(key, 0)
            header = capmod.pack_header(elf_va, gpr, hi, lo, pc, fpr, vfpu, capmod.VFPU_CTRL_DEFAULT, fcr31, tid, tname)
            payload = bytearray(header); payload += struct.pack("<I", len(pages))
            for region, idxp, block in pages:
                payload += struct.pack("<II", region, idxp) + block
            out_dir = A.CTX_DIR / key; out_dir.mkdir(parents=True, exist_ok=True)
            (out_dir / f"{seq}.bin").write_bytes(b"GTDCTX01" + zlib.compress(bytes(payload), 6))
            seen_seq[key] = seq + 1; ctx_counts[key] += 1; written += 1; written_state += 1
            with open(tsv_path, "a") as f:
                f.write("\t".join([route, key, str(seq), str(len(pages)),
                                   f"{args4[0]:08x}:{args4[1]:08x}:{args4[2]:08x}:{args4[3]:08x}",
                                   h[:16], f"work/diff/ctx_ppsspp/{key}/{seq}.bin"]) + "\n")
                f.flush()
            return True

        def wait_stepping(timeout=90):
            for i, x in enumerate(ctl.pending):
                if x.get("event") == "cpu.stepping": return ctl.pending.pop(i)
            ws = ctl.ws; end = time.time() + timeout
            while time.time() < end:
                ws.sock.settimeout(max(1.0, end - time.time()))
                m = ws.recv_json()
                if m.get("event") == "cpu.stepping": return m
            raise TimeoutError("wait_stepping")

        for si, st in enumerate(order):
            written_state = 0
            name = st["name"]
            row = idx.get(name)
            st_us = float(row["us"]) if row else float(st.get("us_after") or st.get("us_before") or 0)
            # swap state's savedata snapshot into the running memstick
            sd = A.get_state_savedata(st, states)
            sd_dst = ms / "PSP" / "SAVEDATA"
            try:
                if sd and Path(sd).exists():
                    if sd_dst.exists(): shutil.rmtree(sd_dst)
                    sd_dst.mkdir(parents=True, exist_ok=True); shutil.copytree(sd, sd_dst, dirs_exist_ok=True)
            except Exception as e: log(f"savedata swap fail {name}: {e}")
            sp = A.get_state_path(st)
            ctl.pending.clear()
            try: ctl.call("replay.abort", timeout=10)
            except Exception: pass
            r, cs = A.load_state_headless(ctl, sp)
            start_us = float(cs.get("us", st_us))
            end_us = start_us + args.window_us
            # input slice: last buttons and last analog <= start, plus all in (start, end]
            recs_idx = [(i, r_) for i, r_ in enumerate(recs)]
            pre0 = None; pre1 = None; win = []
            for i, r_ in recs_idx:
                ts, act, raw = r_
                if ts <= start_us:
                    if act == 0: pre0 = r_
                    elif act == 1: pre1 = r_
                elif ts <= end_us:
                    win.append(r_)
            blob_records = [x for x in (pre0, pre1) if x] + win
            blob = A.make_replay_blob(blob_records)
            if blob:
                try: ctl.call("replay.execute", version=1, base64=base64.b64encode(blob).decode(), timeout=30)
                except Exception as e: log(f"replay execute fail {name}: {e}")
            # run window handling halts
            ctl.call("cpu.runUntilTime", us=float(end_us), timeout=15)
            while True:
                m = wait_stepping()
                hit = m.get("hit")
                if hit and hit.get("kind") == "exec":
                    addr = int(hit.get("address") or hit.get("pc") or 0)
                    if addr in armed:
                        if addr in targets:
                            reached = True
                            if ctx_counts[f"{targets[addr][0]:08x}"] == 0 and written < args.budget and written_state < per_state_budget:
                                try:
                                    if capture_context(addr):
                                        log(f"ctx {targets[addr][0]:08x} {targets[addr][1]} written={written} state={name}")
                                except Exception as e: log(f"ctx fail {addr:08x}: {e}")
                        try: ctl.call("cpu.breakpoint.update", address=addr, enabled=False, log=False, condition="", timeout=15)
                        except Exception: pass
                    ctl.call("cpu.runUntilTime", us=float(end_us), timeout=15)
                    continue
                else:
                    break
            stt = ctl.cpu_status()
            log(f"state {si+1}/{len(order)} {name} manual={bool(st.get('manual'))} start={start_us/1e6:.2f}s end={float(stt.get('us',start_us))/1e6:.2f}s written={written} state_written={written_state}")
            (A.COV / "context_progress.json").write_text(json.dumps({"state": name, "done": si+1, "states": len(order), "written": written}))
    finally:
        A.close_headless(proc, lf)
    out = {"session": str(A.SESS), "route": route, "written": written, "budget": args.budget,
           "only_manual": bool(args.only_manual), "per_state_budget": per_state_budget,
           "contexts_rows_total": sum(ctx_counts.values()), "session_rows": written}
    (A.COV / "context_capture_summary.json").write_text(json.dumps(out, indent=2))
    log(f"done written={written} rows_total={sum(ctx_counts.values())}")

if __name__ == "__main__":
    main()
