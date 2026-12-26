#!/usr/bin/env python3
"""Fast full-session coverage pass (no halts, no events while running).

Arm log-only breakpoints (enabled=False, log=True) on every rewrite target + every
HLE import stub, disable log channels, then for each state-to-state segment:
connect, read cumulative breakpoint hits (bp.list), send cpu.runUntilTime for the
next state us, close the websocket (so no cpu.breakpoint.hit broadcasts are queued
to a client), and wait until the headless PPSSPP CPU goes idle (stepping at target).
Reconnect for the next segment. Writes work/capture/coverage/{targets.tsv,
hle_imports.tsv,summary.json}.
"""
import collections, json, os, sys, time
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools" / "ppsspp"))
sys.path.insert(0, str(ROOT / "tools" / "diffcap"))
import ppsspp_ctl as pp
import capture as capmod
import analyze_capture as A

PORT = 40161
COV = A.COV
SESS = A.SESS
INDEX = A.INDEX

def log(msg):
    print(f"[{time.strftime('%H:%M:%S')}] {msg}", flush=True)

def cpu_ticks(proc):
    try:
        s = Path(f"/proc/{proc.pid}/stat").read_text()
        rp = s.rindex(")")
        f = s[rp+2:].split()
        return int(f[11]) + int(f[12])  # utime, stime
    except Exception:
        return None

def wait_idle(proc, timeout=600, min_wait=1.0):
    t0 = time.time()
    time.sleep(min_wait)
    last = cpu_ticks(proc); last_change = time.time()
    while time.time() - t0 < timeout:
        time.sleep(0.5)
        cur = cpu_ticks(proc)
        if cur is None:
            return True
        if cur != last:
            last = cur; last_change = time.time()
        elif time.time() - last_change >= 1.5:
            return True
    return False

def main():
    COV.mkdir(parents=True, exist_ok=True)
    states, summ = A.load_session()
    idx = {}
    ip = INDEX / "states_index.jsonl"
    if ip.exists():
        for l in ip.read_text().splitlines():
            if l.strip():
                r = json.loads(l); idx[r["name"]] = r
    st_sorted = sorted(states, key=lambda s: (s.get("us_after") or s.get("us_before") or 0))
    start_st = next((s for s in st_sorted if not s.get("manual")), st_sorted[0])
    sp = A.get_state_path(start_st)
    ms = A.prepare_memstick(A.get_state_savedata(start_st, states))
    targets = capmod.collect_targets()
    folder = {}
    for va, (elf_va, name, src) in targets.items():
        try: folder[va] = Path(src).relative_to(ROOT / "rewrite").parts[0]
        except Exception: folder[va] = "?"
    imports = json.loads((ROOT / "tools" / "trace" / "imports.json").read_text())
    imp_by_stub = {r["stub_ram"]: r for r in imports}
    recs = A.parse_inputs_file(SESS / "inputs.replay")
    blob = A.make_replay_blob(recs)
    # chunk boundaries: actual state us from index (fallback recorded), start from loaded state
    chunks = []
    for s in st_sorted:
        row = idx.get(s["name"])
        us = float(row["us"]) if row else float(s.get("us_after") or s.get("us_before") or 0)
        chunks.append((us, s["name"]))
    chunks.sort()
    start_chunk = chunks[0]
    end_us = max(summ.get("final_us") or 0, chunks[-1][0]) + 50000.0
    log(f"targets={len(targets)} states/chunks={len(chunks)} start={start_chunk} end={end_us/1e6:.3f}s")

    # existing context counts & session-new contexts from capture.tsv
    ctx_counts = collections.Counter(); ctx_session = collections.Counter()
    tsv = A.CTX_DIR / "capture.tsv"
    if tsv.exists():
        for line in tsv.read_text().splitlines():
            p = line.split("\t")
            if len(p) >= 3:
                ctx_counts[p[1]] += 1
                if p[0].startswith("session"):
                    ctx_session[p[1]] += 1

    proc, ctl, lf = A.launch_headless(PORT, ms, "coverage_pass.log")
    try:
        r, cs = A.load_state_headless(ctl, sp)
        log(f"loaded {start_st['name']} us={cs.get('us')} pc={int(cs.get('pc',0)):08x}")
        if blob:
            ctl.call("replay.execute", version=1, base64=A.base64.b64encode(blob).decode(), timeout=60)
        for ch in ctl.call("log.channels.list")["channels"]:
            try: ctl.call("log.channel.set", channel=ch["name"], level="error", enabled=False)
            except Exception: pass
        try: ctl.call("broadcast.config.set", disallowed={"logger": True, "game": True, "input": True, "stepping": True})
        except Exception: pass
        t0 = time.time(); armed = 0
        for va in sorted(targets):
            try:
                ctl.call("cpu.breakpoint.add", address=va, log=True, enabled=False, timeout=10); armed += 1
            except Exception as e:
                log(f"add fail {va:08x}: {e}")
            if armed and armed % 5000 == 0:
                log(f"  armed {armed} ({time.time()-t0:.0f}s)")
        for stub in sorted(imp_by_stub):
            try:
                ctl.call("cpu.breakpoint.add", address=stub, log=True, enabled=False, timeout=10); armed += 1
            except Exception: pass
        log(f"armed {armed} log-only breakpoints in {time.time()-t0:.1f}s")
        ctl.ws.sock.close()

        prev_hits = {}
        first = {}
        hit_total = {}
        first_imp = {}; imp_total = {}
        prev_us = float(cs.get("us", 0))
        last_state = start_st["name"]
        states_covered = []
        # include a boundary if a state is earlier than actual loaded us
        boundaries = [c for c in chunks if c[0] > prev_us + 5000]
        boundaries.append((end_us, "final"))
        for bi, (target_us, next_label) in enumerate(boundaries):
            # connect (CPU should be stepping at prev target)
            ctl2, _ = pp.attach(port=PORT, timeout=10)
            try:
                ctl2.call("broadcast.config.set", disallowed={"logger": True, "game": True, "input": True, "stepping": True})
            except Exception: pass
            stt = ctl2.cpu_status()
            cur_us = float(stt.get("us", prev_us))
            lt = ctl2.call("cpu.breakpoint.list", timeout=60)
            cur_hits = {}
            for b in lt.get("breakpoints", []):
                a = int(b.get("address", 0)); h = int(b.get("hits", 0))
                cur_hits[a] = h
            # first-seen in this segment
            for a, h in cur_hits.items():
                old = prev_hits.get(a, 0)
                if h > old:
                    hit_total[a] = hit_total.get(a, 0) + (h - old)
                    if a not in first:
                        first[a] = next_label
            prev_hits = cur_hits
            # run to target then close
            if bi < len(boundaries) - 1:
                ctl2.ws.send_json({"event": "cpu.runUntilTime", "us": float(target_us)})
                time.sleep(0.25)
            try: ctl2.ws.sock.close()
            except Exception: pass
            t0 = time.time()
            ok = wait_idle(proc, timeout=600, min_wait=1.0)
            wall = time.time() - t0
            prev_us = target_us
            log(f"segment {bi+1}/{len(boundaries)} -> {next_label} us={target_us/1e6:.2f}s cpu_was={cur_us/1e6:.2f}s wall={wall:.2f}s idle={ok} first_targets={sum(1 for a,v in first.items() if a in targets)} first_imports={sum(1 for a,v in first.items() if a in imp_by_stub)}")
            cov_by_state = {"segment": bi + 1, "until_state": next_label, "us": target_us,
                            "targets_reached": sum(1 for a in first if a in targets),
                            "hle_reached": sum(1 for a in first if a in imp_by_stub)}
            states_covered.append(cov_by_state)
            (COV / "progress.json").write_text(json.dumps({"cur_us": target_us, "end_us": end_us, "covered_targets": sum(1 for a in first if a in targets), "covered_hle": sum(1 for a in first if a in imp_by_stub), "segments": len(states_covered)}))
            if not ok:
                log("WARNING: cpu did not go idle; stopping"); break
        # final hits already captured at last connect before running? Last boundary executes run then waits; loop's last connect reads hits BEFORE running to end; need reconnect once more after last wait to read final hits!
        ctl3, _ = pp.attach(port=PORT, timeout=10)
        try:
            try: ctl3.call("broadcast.config.set", disallowed={"logger": True, "game": True, "input": True, "stepping": True})
            except Exception: pass
            lt = ctl3.call("cpu.breakpoint.list", timeout=60)
            cur_hits = {int(b.get("address", 0)): int(b.get("hits", 0)) for b in lt.get("breakpoints", [])}
            for a, h in cur_hits.items():
                old = prev_hits.get(a, 0)
                if h > old:
                    hit_total[a] = hit_total.get(a, 0) + (h - old)
                    if a not in first:
                        first[a] = "final"
            stf = ctl3.cpu_status()
            final_us = float(stf.get("us", 0))
        finally:
            try: ctl3.ws.sock.close()
            except Exception: pass
        log(f"final cpu us={final_us/1e6:.3f} reached targets={sum(1 for a in first if a in targets)} hle={sum(1 for a in first if a in imp_by_stub)}")
    finally:
        A.close_headless(proc, lf)

    # write coverage outputs
    reached = {a for a in first if a in targets}
    with open(COV / "targets.tsv", "w") as f:
        f.write("elf_va\truntime_va\tname\tfolder\treached\thits\tfirst_state\texisting_contexts\tnew_contexts\n")
        for va in sorted(targets):
            elf_va, name, src = targets[va]
            key = f"{elf_va:08x}"
            f.write("\t".join([key, f"{va:08x}", name, folder.get(va, "?"), "1" if va in reached else "0",
                               str(hit_total.get(va, 0)), first.get(va, ""), str(ctx_counts.get(key, 0)), str(ctx_session.get(key, 0))]) + "\n")
    with open(COV / "hle_imports.tsv", "w") as f:
        f.write("stub_ram\tlib\tnid\tname\treached\thits\tfirst_state\n")
        for stub in sorted(imp_by_stub):
            rec = imp_by_stub[stub]
            f.write("\t".join([f"{stub:08x}", rec["lib"], rec["nid_hex"], rec["name"], "1" if stub in first else "0",
                               str(hit_total.get(stub, 0)), first.get(stub, "")]) + "\n")
    by_folder = collections.defaultdict(lambda: [0, 0, 0, 0])  # targets, reached, existing ctx funcs, session ctx funcs
    for va, (elf_va, name, src) in targets.items():
        fo = folder.get(va, "?")
        key = f"{elf_va:08x}"
        by_folder[fo][0] += 1
        if va in reached: by_folder[fo][1] += 1
        if ctx_counts.get(key, 0) > 0: by_folder[fo][2] += 1
        if ctx_session.get(key, 0) > 0: by_folder[fo][3] += 1
    summ_cov = {"targets": len(targets), "targets_reached": len(reached),
                "hle_imports_total": len(imp_by_stub), "hle_imports_reached": sum(1 for a in first if a in imp_by_stub),
                "contexts_rows_total": sum(ctx_counts.values()), "contexts_session_rows": sum(ctx_session.values()),
                "functions_with_contexts": sum(1 for k, v in ctx_counts.items() if v > 0),
                "functions_with_session_contexts": sum(1 for k, v in ctx_session.items() if v > 0),
                "states_covered": states_covered, "final_us": final_us,
                "by_folder": {k: {"targets": v[0], "reached": v[1], "with_contexts": v[2], "session_new_contexts": v[3]} for k, v in sorted(by_folder.items())}}
    (COV / "summary.json").write_text(json.dumps(summ_cov, indent=2))
    log("done: " + json.dumps({k: summ_cov[k] for k in ("targets", "targets_reached", "hle_imports_total", "hle_imports_reached", "contexts_rows_total", "contexts_session_rows", "functions_with_contexts", "functions_with_session_contexts")}))

if __name__ == "__main__":
    main()
