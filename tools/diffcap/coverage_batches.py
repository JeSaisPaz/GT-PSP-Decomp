#!/usr/bin/env python3
"""Fast full-session function/HLE coverage in batches (<=3000 log-only breakpoints per
replay pass). One headless PPSSPP per batch, fresh state s_000 + replay inputs, no
client connected while running so cpu.breakpoint.hit broadcasts are suppressed;
hits are read from cpu.breakpoint.list after the run. Writes targets.tsv,
hle_imports.tsv, summary.json under work/capture/coverage/."""
import collections, base64, json, sys, time
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools" / "ppsspp"))
sys.path.insert(0, str(ROOT / "tools" / "diffcap"))
import ppsspp_ctl as pp
import capture as capmod
import analyze_capture as A

PORT = 40161
COV = A.COV
BATCH = 3000

def log(m): print(f"[{time.strftime('%H:%M:%S')}] {m}", flush=True)

def ticks(proc):
    try:
        s = Path(f"/proc/{proc.pid}/stat").read_text(); f = s[s.rindex(")")+2:].split()
        return int(f[11]) + int(f[12])
    except Exception:
        return None

def wait_idle(proc, timeout=300):
    t0 = time.time(); time.sleep(0.4); last = ticks(proc); chg = time.time()
    while time.time() - t0 < timeout:
        time.sleep(0.25); cur = ticks(proc)
        if cur is None: return True
        if cur != last: last = cur; chg = time.time()
        elif time.time() - chg >= 0.7: return True
    return False

def run_batch(targets_batch, import_addrs, state_path, memstick, blob, end_us):
    ms = A.prepare_memstick(memstick)
    proc, ctl, lf = A.launch_headless(PORT, ms, "coverage_batch.log")
    try:
        r, cs = A.load_state_headless(ctl, state_path)
        if blob:
            ctl.call("replay.execute", version=1, base64=base64.b64encode(blob).decode(), timeout=60)
        for ch in ctl.call("log.channels.list")["channels"]:
            try: ctl.call("log.channel.set", channel=ch["name"], level="error", enabled=False)
            except Exception: pass
        try: ctl.call("broadcast.config.set", disallowed={"logger": True, "game": True, "input": True, "stepping": True})
        except Exception: pass
        addrs = list(targets_batch) + list(import_addrs)
        t0 = time.time()
        for a in addrs:
            try: ctl.call("cpu.breakpoint.add", address=a, log=True, enabled=False, timeout=10)
            except Exception as e: log(f"add fail {a:08x}: {e}")
        arm_s = time.time() - t0
        ctl.ws.send_json({"event": "cpu.runUntilTime", "us": float(end_us)})
        time.sleep(0.2)
        try: ctl.ws.sock.close()
        except Exception: pass
        t0 = time.time(); ok = wait_idle(proc, timeout=300); run_s = time.time() - t0
        c2, _ = pp.attach(port=PORT, timeout=10)
        try:
            try: c2.call("broadcast.config.set", disallowed={"logger": True, "game": True, "input": True, "stepping": True})
            except Exception: pass
            stt = c2.cpu_status()
            lt = c2.call("cpu.breakpoint.list", timeout=120)
            hits = {int(b.get("address", 0)): int(b.get("hits", 0)) for b in lt.get("breakpoints", [])}
            us_end = float(stt.get("us", 0))
        finally:
            try: c2.ws.sock.close()
            except Exception: pass
        return hits, us_end, arm_s, run_s, ok
    finally:
        A.close_headless(proc, lf)

def main():
    COV.mkdir(parents=True, exist_ok=True)
    states, summ = A.load_session()
    st_sorted = sorted(states, key=lambda s: (s.get("us_after") or s.get("us_before") or 0))
    start_st = next((s for s in st_sorted if not s.get("manual")), st_sorted[0])
    sp = A.get_state_path(start_st)
    sd = A.get_state_savedata(start_st, states)
    # base memstick (copied fresh per batch by run_batch)
    # store snapshot path separately
    idx = {}
    ip = A.INDEX / "states_index.jsonl"
    if ip.exists():
        for l in ip.read_text().splitlines():
            if l.strip():
                r = json.loads(l); idx[r["name"]] = r
    max_state_us = max((float(idx[s["name"]]["us"]) for s in st_sorted if s["name"] in idx), default=0)
    end_us = max(summ.get("final_us") or 0, max_state_us) + 10000.0
    recs = A.parse_inputs_file(A.SESS / "inputs.replay")
    blob = A.make_replay_blob(recs)
    targets = capmod.collect_targets()
    folder = {}
    for va, (elf_va, name, src) in targets.items():
        try: folder[va] = Path(src).relative_to(ROOT / "rewrite").parts[0]
        except Exception: folder[va] = "?"
    imports = json.loads((ROOT / "tools" / "trace" / "imports.json").read_text())
    imp_by_stub = {r["stub_ram"]: r for r in imports}
    ctx_counts = collections.Counter(); ctx_session = collections.Counter()
    tsv = A.CTX_DIR / "capture.tsv"
    if tsv.exists():
        for line in tsv.read_text().splitlines():
            p = line.split("\t")
            if len(p) >= 3:
                ctx_counts[p[1]] += 1
                if p[0].startswith("session"): ctx_session[p[1]] += 1
    all_targets = sorted(targets)
    batches = [all_targets[i:i+BATCH] for i in range(0, len(all_targets), BATCH)]
    log(f"targets={len(targets)} batches={len(batches)} batch={BATCH} end_us={end_us/1e6:.3f}s start={start_st['name']}")

    first = {}; hit_total = {}; imports_first = {}
    base_memstick = sd  # snapshot dir; run_batch will prepare from this snapshot? need A.prepare_memstick takes snapshot dir
    # run_batch currently calls A.prepare_memstick(memstick) where memstick arg must be snapshot dir
    for bi, batch in enumerate(batches):
        imp_addrs = sorted(imp_by_stub) if bi == 0 else []
        # start memstick from snapshot dir
        hits, us_end, arm_s, run_s, ok = run_batch(batch, imp_addrs, sp, sd, blob, end_us)
        reached_b = 0
        for a in batch:
            if a in imp_by_stub:
                if hits.get(a, 0) > 0:
                    imports_first[a] = hits[a]; reached_b += 1
                    continue
            h = hits.get(a, 0)
            if h > 0:
                first[a] = "session"; hit_total[a] = h; reached_b += 1
        for a in imp_addrs:
            if hits.get(a, 0) > 0 and a not in imports_first:
                imports_first[a] = hits[a]
        log(f"batch {bi+1}/{len(batches)} targets={len(batch)} reached={reached_b} arm={arm_s:.1f}s run={run_s:.1f}s idle={ok} us_end={us_end/1e6:.2f}s total_reached={len(first)} hle={len(imports_first)}")
        (COV / "progress.json").write_text(json.dumps({"batch": bi+1, "batches": len(batches), "reached_targets": len(first), "reached_hle": len(imports_first), "end_us": end_us}))
    reached = set(first)
    with open(COV / "targets.tsv", "w") as f:
        f.write("elf_va\truntime_va\tname\tfolder\treached\thits\tfirst_state\texisting_contexts\tnew_contexts\n")
        for va in all_targets:
            elf_va, name, src = targets[va]; key = f"{elf_va:08x}"
            f.write("\t".join([key, f"{va:08x}", name, folder.get(va, "?"), "1" if va in reached else "0",
                               str(hit_total.get(va, 0)), "session" if va in reached else "", str(ctx_counts.get(key, 0)), str(ctx_session.get(key, 0))]) + "\n")
    with open(COV / "hle_imports.tsv", "w") as f:
        f.write("stub_ram\tlib\tnid\tname\treached\thits\n")
        for stub in sorted(imp_by_stub):
            rec = imp_by_stub[stub]
            f.write("\t".join([f"{stub:08x}", rec["lib"], rec["nid_hex"], rec["name"], "1" if stub in imports_first else "0", str(imports_first.get(stub, 0))]) + "\n")
    by_folder = collections.defaultdict(lambda: [0, 0, 0, 0])
    for va, (elf_va, name, src) in targets.items():
        fo = folder.get(va, "?"); key = f"{elf_va:08x}"
        by_folder[fo][0] += 1
        if va in reached: by_folder[fo][1] += 1
        if ctx_counts.get(key, 0) > 0: by_folder[fo][2] += 1
        if ctx_session.get(key, 0) > 0: by_folder[fo][3] += 1
    summ_cov = {"targets": len(targets), "targets_reached": len(reached),
                "hle_imports_total": len(imp_by_stub), "hle_imports_reached": len(imports_first),
                "contexts_rows_total": sum(ctx_counts.values()), "contexts_session_rows": sum(ctx_session.values()),
                "functions_with_contexts": sum(1 for v in ctx_counts.values() if v > 0),
                "functions_with_session_contexts": sum(1 for v in ctx_session.values() if v > 0),
                "end_us": end_us,
                "by_folder": {k: {"targets": v[0], "reached": v[1], "with_contexts": v[2], "session_new_contexts": v[3]} for k, v in sorted(by_folder.items())}}
    (COV / "summary.json").write_text(json.dumps(summ_cov, indent=2))
    log("done: " + json.dumps({k: summ_cov[k] for k in ("targets", "targets_reached", "hle_imports_total", "hle_imports_reached", "contexts_rows_total", "contexts_session_rows", "functions_with_contexts", "functions_with_session_contexts")}))
    # reset progress to done
    (COV / "progress.json").write_text(json.dumps({"done": True, "reached_targets": len(reached), "reached_hle": len(imports_first)}))

if __name__ == "__main__":
    main()
