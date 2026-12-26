#!/usr/bin/env python3
"""Live session recorder for the Windows PPSSPP v2.0 build (port 40150).

- Launches PPSSPP (windowed, dedicated memstick/config/ISO under C:\\gtcapture),
  mirrors the controller config, and waits for the game.
- Records a light input stream with PPSSPP's own replay recorder: every
  `--flush-interval` it calls replay.flush, filters out non-input items and
  appends only BUTTONS/ANALOG records to session/inputs.replay (17-byte
  ReplayItemHeader records, timestamps = CoreTiming global us).
- Saves periodic save states (every `--state-interval`, default 60 s) via
  game.state.save, with a savedata snapshot alongside each state, plus any
  manual PPSSPP savestates that appear in the memstick state dir.
- No breakpoints/screenshots/log broadcasts are armed live (broadcasts
  disallowed), so gameplay is not slowed.
- Stop by creating session/stop or sending SIGTERM/SIGINT; it then flushes,
  takes a final state if the game is alive, and writes summary.json.
"""
import argparse, base64, json, os, shutil, signal, struct, subprocess, sys, time
from datetime import datetime, timezone
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools" / "ppsspp"))
import ppsspp_ctl as pp

WIN_BASE = Path("/mnt/c/gtcapture")
WIN_EXE = r"C:\gtcapture\ppsspp-v2\PPSSPPWindows64.exe"
WIN_ISO = r"C:\gtcapture\gt.iso"
WIN_CONFIG = r"C:\gtcapture\config\ppsspp.ini"
WIN_CONTROLS = r"C:\gtcapture\config\controls.ini"
WIN_MEMSTICK = r"C:\gtcapture\memstick"
WIN_STATES_DIRNAME = "states"
WIN_STATES = Path(r"C:\gtcapture\states") if os.name == "nt" else WIN_BASE / "states"
PS = "/mnt/c/Windows/System32/WindowsPowerShell/v1.0/powershell.exe"
DEFAULT_PORT = 40150

stop_flag = False

def log(msg, fh=None):
    line = f"[{datetime.now(timezone.utc).strftime('%H:%M:%S')}] {msg}"
    print(line, flush=True)
    if fh:
        fh.write(line + "\n"); fh.flush()

def launch_ppsspp(start_state=None):
    args = ["--debugger=%d" % DEFAULT_PORT, "--windowed",
            f"--memstick={WIN_MEMSTICK}", f"--config={WIN_CONFIG}",
            f"--controlconfig={WIN_CONTROLS}"]
    if start_state:
        args.append("--state=" + str(start_state).replace("/", "\\"))
    args.append(WIN_ISO)
    ps = ("Start-Process -FilePath '%s' -ArgumentList %s" %
          (WIN_EXE, ",".join("'" + a.replace("'", "''") + "'" for a in args)))
    subprocess.run([PS, "-NoProfile", "-Command", ps], check=True)

def parse_replay(raw):
    """Yield input-only ReplayItemHeader records (17 B each); count all actions."""
    pos = 0
    out = bytearray()
    acts = {}
    while pos + 17 <= len(raw):
        act = raw[pos]
        ts = struct.unpack_from("<Q", raw, pos + 1)[0]
        hdr = raw[pos:pos + 17]
        size = struct.unpack_from("<I", raw, pos + 9)[0]
        pos += 17
        if act & 0x80:
            pos += size
        acts[act] = acts.get(act, 0) + 1
        if act in (0x00, 0x01):
            out += hdr
    return bytes(out), acts

def main():
    global stop_flag
    ap = argparse.ArgumentParser()
    ap.add_argument("--port", type=int, default=DEFAULT_PORT)
    ap.add_argument("--session", default=str(ROOT / "work" / "capture" / "session"))
    ap.add_argument("--flush-interval", type=float, default=15.0)
    ap.add_argument("--state-interval", type=float, default=60.0)
    ap.add_argument("--no-launch", action="store_true")
    ap.add_argument("--duration", type=float, default=0, help="test only: stop after N s wall")
    ap.add_argument("--skip-first-state", action="store_true")
    ap.add_argument("--win-states-name", default="states", help="subdir under C:\\gtcapture for states")
    ap.add_argument("--start-state", default="", help="Windows path to .ppst to load at launch")
    args = ap.parse_args()

    sess = Path(args.session)
    sess.mkdir(parents=True, exist_ok=True)
    logf = open(sess / "live.log", "a")
    replay_path = sess / "inputs.replay"
    if replay_path.exists():
        replay_path.unlink()
    states_jsonl = open(sess / "states.jsonl", "a")
    flush_jsonl = open(sess / "flush_index.jsonl", "a")
    status_path = sess / "status.json"
    stop_path = sess / "stop"

    def on_signal(signum, frame):
        global stop_flag
        stop_flag = True
    signal.signal(signal.SIGINT, on_signal)
    signal.signal(signal.SIGTERM, on_signal)

    if args.duration == 0 and stop_path.exists():
        stop_path.unlink()

    started_utc = datetime.now(timezone.utc).isoformat()
    win_states_name = args.win_states_name
    if not args.no_launch:
        log(f"launching PPSSPP start_state={args.start_state!r}", logf); launch_ppsspp(args.start_state)

    # connect
    ctl = None; deadline = time.time() + 45
    last_err = None
    while time.time() < deadline and not stop_flag:
        try:
            ctl, _ = pp.attach(port=args.port, timeout=3)
            break
        except Exception as e:
            last_err = e; time.sleep(0.5)
    if ctl is None:
        log(f"could not attach: {last_err}", logf); return 1
    v = ctl.version()
    log(f"attached: {v}", logf)
    # quiet broadcasts
    try:
        ctl.call("broadcast.config.set", disallowed={"logger": True, "game": True, "stepping": True, "input": True})
    except Exception as e:
        log(f"broadcast.config.set failed: {e}", logf)
    # wait for game to finish boot and be running
    st = None; deadline = time.time() + 120
    while time.time() < deadline and not stop_flag:
        try:
            st = ctl.status()
            cs = ctl.cpu_status()
            if st.get("game") and int(cs.get("us", 0)) > 0:
                break
        except Exception as e:
            log(f"wait status err: {e}", logf)
        time.sleep(0.25)
    if not (st and st.get("game")):
        log(f"game never reached running: {st}", logf); return 1
    try:
        if cs.get("stepping"):
            ctl.send("cpu.resume")
            time.sleep(1.0)
            cs = ctl.cpu_status()
        for _ in range(20):
            cs2 = ctl.cpu_status()
            if float(cs2.get("us", 0)) != float(cs.get("us", 0)):
                cs = cs2; break
            time.sleep(0.25)
    except Exception as e:
        log(f"ensure running: {e}", logf)
    log(f"game {st['game']} us={cs.get('us')} pc={hex(int(cs.get('pc',0)))} stepping={cs.get('stepping')}", logf)

    # start input recording (retry until saving true)
    saving = False
    for i in range(20):
        try:
            ctl.call("replay.begin", timeout=10)
            rs = ctl.call("replay.status", timeout=10)
            if rs.get("saving"):
                saving = True; break
        except Exception as e:
            log(f"replay.begin retry {i}: {e}", logf)
        time.sleep(0.5)
    if not saving:
        log("replay.begin did not start saving", logf); return 1
    log("replay recording started", logf)

    stats = {"started_utc": started_utc, "port": args.port, "game": st["game"],
             "states": 0, "manual_states": 0, "flushes": 0, "raw_bytes": 0,
             "input_bytes": 0, "input_records": 0, "action_counts": {}, "stopped_utc": None,
             "final_us": None, "launch": not args.no_launch}
    t_start = time.time()
    next_flush = t_start
    next_state = t_start + (0 if not args.skip_first_state else args.state_interval)
    state_no = 0
    seen_manual = {}
    manual_dir = WIN_BASE / "memstick" / "PSP" / "PPSSPP_STATE"
    win_states = WIN_BASE / win_states_name; win_states.mkdir(parents=True, exist_ok=True)

    def flush_inputs():
        r = ctl.call("replay.flush", timeout=60)
        raw = base64.b64decode(r.get("base64", ""))
        inp, acts = parse_replay(raw)
        if inp:
            with open(replay_path, "ab") as f:
                f.write(inp); f.flush(); os.fsync(f.fileno())
        stats["flushes"] += 1; stats["raw_bytes"] += len(raw); stats["input_bytes"] += len(inp)
        stats["input_records"] += len(inp) // 17
        for a, c in acts.items():
            stats["action_counts"][str(a)] = stats["action_counts"].get(str(a), 0) + c
        try: us = ctl.cpu_status().get("us")
        except Exception: us = None
        rec = {"flush": stats["flushes"], "wall_utc": datetime.now(timezone.utc).isoformat(),
               "us": us, "raw_bytes": len(raw), "input_bytes": len(inp),
               "input_records": len(inp)//17, "actions": {str(k): v for k, v in acts.items()}}
        if raw:
            flush_jsonl.write(json.dumps(rec) + "\n"); flush_jsonl.flush()
            log(f"flush raw={len(raw)} input={len(inp)} records={len(inp)//17} acts={acts} us={us}", logf)
        return rec

    def save_state(tag="s"):
        nonlocal state_no
        name = f"{tag}_{state_no:03d}"
        wpath = f"C:\\gtcapture\\{win_states_name}\\{name}.ppst"
        us_before = None
        try: us_before = ctl.cpu_status().get("us")
        except Exception: pass
        t0 = time.time()
        r = ctl.call("game.state.save", path=wpath, wait=True, timeout=120)
        dt = time.time() - t0
        try: us_after = ctl.cpu_status().get("us")
        except Exception: us_after = None
        # savedata snapshot
        snap = sess / "savedata" / name
        sd = WIN_BASE / "memstick" / "PSP" / "SAVEDATA"
        try:
            if snap.exists(): shutil.rmtree(snap)
            if sd.exists():
                snap.mkdir(parents=True, exist_ok=True)
                shutil.copytree(sd, snap, dirs_exist_ok=True)
        except Exception as e:
            log(f"savedata snapshot failed: {e}", logf)
        rec = {"index": state_no, "name": name, "file": str(win_states / f"{name}.ppst"),
               "wsl_path": str(win_states / f"{name}.ppst"),
               "wall_utc": datetime.now(timezone.utc).isoformat(),
               "us_before": us_before, "us_after": us_after, "save_wall_s": round(dt, 3),
               "message": r.get("message"), "savedata": str(snap), "manual": False}
        states_jsonl.write(json.dumps(rec) + "\n"); states_jsonl.flush()
        state_no += 1; stats["states"] += 1
        log(f"state {name}: {r.get('message')} us_before={us_before} us_after={us_after} save_wall={dt:.2f}s", logf)
        return rec

    def check_manual_states():
        try:
            if not manual_dir.exists(): return
            for f in sorted(manual_dir.glob("*.ppst")):
                stt = f.stat()
                key = (f.name, stt.st_size, int(stt.st_mtime))
                if key == seen_manual.get(f.name): continue
                if stt.st_size < 100000: continue
                time.sleep(0.4)
                st2 = f.stat()
                if st2.st_size != stt.st_size: continue
                seen_manual[f.name] = (f.name, st2.st_size, int(st2.st_mtime))
                dst = sess / f"manual_{stats['manual_states']:03d}_{f.stem}.ppst"
                shutil.copy2(f, dst)
                try: us = ctl.cpu_status().get("us")
                except Exception: us = None
                rec = {"index": state_no - 1, "name": dst.stem, "file": str(dst), "wsl_path": str(dst),
                       "wall_utc": datetime.now(timezone.utc).isoformat(), "us_before": us, "us_after": us,
                       "save_wall_s": None, "message": "manual F2", "savedata": None, "manual": True}
                states_jsonl.write(json.dumps(rec) + "\n"); states_jsonl.flush()
                stats["manual_states"] += 1
                log(f"manual state {f.name} -> {dst}", logf)
        except Exception as e:
            log(f"manual state check failed: {e}", logf)

    try:
        while True:
            now = time.time()
            if args.duration and now - t_start >= args.duration:
                log("duration reached", logf); break
            if stop_flag or (args.duration == 0 and stop_path.exists()):
                log("stop requested", logf); break
            if now >= next_flush:
                try:
                    flush_inputs()
                except Exception as e:
                    log(f"flush failed: {e}", logf)
                next_flush = now + args.flush_interval
            if now >= next_state:
                try:
                    save_state()
                except Exception as e:
                    log(f"state save failed: {e}", logf)
                next_state = time.time() + args.state_interval
            check_manual_states()
            try:
                c = ctl.cpu_status()
                gs = ctl.status()
                if not gs.get("game"):
                    log("game no longer running", logf); break
                alive = {"us": c.get("us"), "pc": c.get("pc"), "stepping": c.get("stepping"),
                         "wall_utc": datetime.now(timezone.utc).isoformat(),
                         **{k: stats[k] for k in ("states", "manual_states", "flushes", "input_bytes", "input_records")}}
                status_path.write_text(json.dumps(alive))
                stats["final_us"] = c.get("us")
            except Exception as e:
                log(f"status failed: {e}", logf)
                break
            time.sleep(0.5)
    finally:
        try: flush_inputs()
        except Exception as e: log(f"final flush failed: {e}", logf)
        try:
            if not args.duration:
                save_state("final")
        except Exception as e: log(f"final state failed: {e}", logf)
        try: ctl.call("replay.abort", timeout=10)
        except Exception: pass
        stats["stopped_utc"] = datetime.now(timezone.utc).isoformat()
        (sess / "summary.json").write_text(json.dumps(stats, indent=2))
        log(f"summary: {stats}", logf)
        logf.close(); states_jsonl.close(); flush_jsonl.close()
        try:
            status_path.write_text(json.dumps({"stopped": True, **stats}))
        except Exception: pass
    return 0

if __name__ == "__main__":
    sys.exit(main())
