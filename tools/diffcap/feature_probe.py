#!/usr/bin/env python3
"""Per-state feature probe: for each of the 13 captured states load the state, run 1 s
emulated with log-only breakpoints (no client while running) on a stratified sample of
rewrite targets (up to 80 per subsystem folder, all if <=80) plus all 329 HLE import
stubs, and report functions/imports active on each screen. Cheap surrogate for full
session coverage; plus 537 boot contexts captured earlier."""
import argparse, base64, collections, json, sys, time
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools" / "ppsspp"))
sys.path.insert(0, str(ROOT / "tools" / "diffcap"))
import ppsspp_ctl as pp
import capture as capmod
import analyze_capture as A

PORT = 40164

def log(m): print(f"[{time.strftime('%H:%M:%S')}] {m}", flush=True)

def ticks(proc):
    s = Path(f"/proc/{proc.pid}/stat").read_text(); f = s[s.rindex(")")+2:].split()
    return int(f[11]) + int(f[12])

def wait_idle(proc, timeout=120):
    t0 = time.time(); time.sleep(0.4); last = ticks(proc); chg = time.time()
    while time.time() - t0 < timeout:
        time.sleep(0.25); cur = ticks(proc)
        if cur != last: last = cur; chg = time.time()
        elif time.time() - chg >= 0.7: return True
    return False

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--session-dir", default="")
    ap.add_argument("--probe-seconds", type=float, default=1.0)
    args = ap.parse_args()
    if args.session_dir:
        A.SESS = Path(args.session_dir).resolve(); A.AN = A.SESS / "analysis"; A.INDEX = A.SESS / "index"; A.FRAMES = A.SESS / "frames"; A.COV = A.SESS / "coverage"
    cov = A.COV; cov.mkdir(parents=True, exist_ok=True)
    states, summ = A.load_session()
    states = sorted(states, key=lambda s: (s.get("us_after") or s.get("us_before") or 0))
    sp0 = A.get_state_path(states[0])
    ms = A.prepare_memstick(A.get_state_savedata(states[0], states))
    targets = capmod.collect_targets()
    folder = {}
    by_folder = collections.defaultdict(list)
    for va, (elf_va, name, src) in sorted(targets.items()):
        try: fo = Path(src).relative_to(ROOT / "rewrite").parts[0]
        except Exception: fo = "?"
        folder[va] = fo; by_folder[fo].append(va)
    sample = []
    for fo, vas in sorted(by_folder.items()):
        sample.extend(vas[:80])
    imports = json.loads((ROOT / "tools" / "trace" / "imports.json").read_text())
    imp_addrs = sorted(r["stub_ram"] for r in imports)
    log(f"states={len(states)} targets={len(targets)} sampled={len(sample)} folders={len(by_folder)} imports={len(imp_addrs)}")
    proc, ctl, lf = A.launch_headless(PORT, ms, "feature_probe.log")
    try:
        for ch in ctl.call("log.channels.list")["channels"]:
            try: ctl.call("log.channel.set", channel=ch["name"], level="error", enabled=False)
            except Exception: pass
        try: ctl.call("broadcast.config.set", disallowed={"logger": True, "game": True, "input": True, "stepping": True})
        except Exception: pass
        # load first state before arming? arm while entry stepping; just add bps
        addrs = sample + imp_addrs
        t0 = time.time()
        for a in addrs:
            try: ctl.call("cpu.breakpoint.add", address=a, log=True, enabled=False, timeout=10)
            except Exception as e: log(f"add fail {a:08x}: {e}")
        log(f"armed {len(addrs)} bps in {time.time()-t0:.1f}s")
        prev_hits = {}
        target_states = {}; import_states = {}; target_hits = {}; import_hits = {}
        per_state = []
        sample_set = set(sample); imp_set = set(imp_addrs)
        ctl.ws.sock.close()
        # reconnect for first state load
        ctl, _ = pp.attach(port=PORT, timeout=10)
        try: ctl.call("broadcast.config.set", disallowed={"logger": True, "game": True, "input": True, "stepping": True})
        except Exception: pass
        for si, st in enumerate(states):
            name = st["name"]
            sp = A.get_state_path(st)
            r, cs = A.load_state_headless(ctl, sp)
            start_us = float(cs.get("us", 0))
            target = start_us + args.probe_seconds * 1_000_000.0
            ctl.ws.send_json({"event": "cpu.runUntilTime", "us": float(target)})
            time.sleep(0.2); ctl.ws.sock.close()
            ok = wait_idle(proc, timeout=120)
            ctl, _ = pp.attach(port=PORT, timeout=10)
            try: ctl.call("broadcast.config.set", disallowed={"logger": True, "game": True, "input": True, "stepping": True})
            except Exception: pass
            stt = ctl.cpu_status()
            lt = ctl.call("cpu.breakpoint.list", timeout=60)
            cur = {int(b.get("address", 0)): int(b.get("hits", 0)) for b in lt.get("breakpoints", [])}
            nt = ni = 0; nht = nhi = 0
            for a, h in cur.items():
                old = prev_hits.get(a, 0)
                if h > old:
                    d = h - old
                    if a in sample_set:
                        target_states.setdefault(a, []).append(name)
                        target_hits[a] = target_hits.get(a, 0) + d; nt += 1; nht += d
                    elif a in imp_set:
                        import_states.setdefault(a, []).append(name)
                        import_hits[a] = import_hits.get(a, 0) + d; ni += 1; nhi += d
            prev_hits = cur
            per_state.append({"state": name, "us": start_us, "targets_hit": nt, "imports_hit": ni, "target_hits": nht, "import_hits": nhi})
            log(f"probe {name} us={start_us/1e6:.1f}s targets={nt} imports={ni} idle={ok} cpu_us={stt.get('us',0)/1e6:.2f}")
            if not ok:
                log("warning: idle timeout")
    finally:
        A.close_headless(proc, lf)
    # write outputs
    with open(cov / "target_probe.tsv", "w") as f:
        f.write("elf_va\truntime_va\tname\tfolder\tsampled\treached\tstates\thits\texisting_contexts\n")
        for va in sample:
            elf_va, name, src = targets[va]
            f.write("\t".join([f"{elf_va:08x}", f"{va:08x}", name, folder.get(va, "?"), "1",
                               "1" if va in target_states else "0", ",".join(target_states.get(va, [])),
                               str(target_hits.get(va, 0))]) + "\n")
    with open(cov / "hle_probe.tsv", "w") as f:
        f.write("stub_ram\tlib\tnid\tname\treached\tstates\thits\n")
        recs_by_stub = {r["stub_ram"]: r for r in imports}
        for stub in imp_addrs:
            rec = recs_by_stub[stub]
            f.write("\t".join([f"{stub:08x}", rec["lib"], rec["nid_hex"], rec["name"],
                               "1" if stub in import_states else "0", ",".join(import_states.get(stub, [])),
                               str(import_hits.get(stub, 0))]) + "\n")
    ofold = collections.defaultdict(lambda: [0, 0])
    for va in sample:
        fo = folder.get(va, "?"); ofold[fo][0] += 1
        if va in target_states: ofold[fo][1] += 1
    sessions_ctx = collections.Counter(); ctx_all = collections.Counter()
    for line in (A.CTX_DIR / "capture.tsv").read_text().splitlines():
        p = line.split("\t")
        if len(p) >= 3:
            ctx_all[p[1]] += 1
            if p[0].startswith("session"): sessions_ctx[p[1]] += 1
    out = {"probe_seconds_per_state": 1.0, "states": per_state,
           "sampled_targets": len(sample), "sampled_targets_reached": len(target_states),
           "hle_imports": len(imp_addrs), "hle_imports_reached": len(import_states),
           "by_folder_sample": {k: {"sampled": v[0], "reached": v[1]} for k, v in sorted(ofold.items())},
           "session_new_contexts": sum(sessions_ctx.values()),
           "contexts_rows_total": sum(ctx_all.values())}
    (cov / "probe_summary.json").write_text(json.dumps(out, indent=2))
    log(f"done sampled_reached={len(target_states)}/{len(sample)} hle_reached={len(import_states)}/{len(imp_addrs)}")

if __name__ == "__main__":
    main()
