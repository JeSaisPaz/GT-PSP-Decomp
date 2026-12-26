#!/usr/bin/env python3
"""Post-session analysis of the live capture (work/capture/session).

Stages:
  states   index every periodic/manual state: load in headless PPSSPP, screenshot,
           dHash, threads, us; -> work/capture/index/states_index.jsonl + shots/
  frames   for selected states (default all): screenshot + gpu.record.dump ->
           work/capture/frames/<name>/{shot.png,frame.ppdmp,meta.json}
  capture  one continuous replay from the first state through the final us with
           inputs.replay: halt breakpoints on every rewrite target + every HLE import
           stub; each target hit once for coverage (some captured as new contexts
           for work/diff/ctx_ppsspp) -> work/capture/coverage/ + new contexts.

Headless PPSSPP runs on a private port (default 40161) with a private memstick and
the clean capture config; never touches live port 40150 or other agents' sessions.
"""
import argparse, base64, collections, hashlib, json, os, re, shutil, struct, subprocess, sys, time, zlib
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools" / "ppsspp"))
sys.path.insert(0, str(ROOT / "tools" / "diffcap"))
sys.path.insert(0, str(ROOT / "tools" / "ge"))
import ppsspp_ctl as pp
import capture as capmod
from compare_image import read_png

SESS = ROOT / "work" / "capture" / "session"
AN = ROOT / "work" / "capture" / "analysis"
INDEX = ROOT / "work" / "capture" / "index"
FRAMES = ROOT / "work" / "capture" / "frames"
COV = ROOT / "work" / "capture" / "coverage"
CTX_DIR = ROOT / "work" / "diff" / "ctx_ppsspp"
CONFIG = ROOT / "work" / "capture" / "config" / "ppsspp.ini"
CONTROLS = ROOT / "ppsspp" / "config" / "controls.ini"
HEADLESS = ROOT / "ppsspp" / "AppDir" / "bin" / "PPSSPPHeadless"
ISO = ROOT / "ISO" / "Gran Turismo.iso"
BASE_MEMSTICK = ROOT / "work" / "capture" / "memstick"   # pristine pre-session memstick
PORT = 40161
RAM_SIZE = 32 * 1024 * 1024
VRAM_SIZE = 2 * 1024 * 1024
PAGE = 4096
USER_RAM = 0x08800000
VRAM_BASE = 0x04000000
LOAD = 0x08804000


def log(msg):
    print(f"[{time.strftime('%H:%M:%S')}] {msg}", flush=True)


def load_session():
    states = [json.loads(l) for l in (SESS / "states.jsonl").read_text().splitlines() if l.strip()]
    summ = json.loads((SESS / "summary.json").read_text())
    return states, summ


def local_states_dir():
    AN.mkdir(parents=True, exist_ok=True)
    d = AN / "states"
    d.mkdir(exist_ok=True)
    return d


def get_state_path(st):
    """Copy state from C:/session manual into analysis/states once; return local path."""
    src = Path(st["file"])
    dst = local_states_dir() / (st["name"] + ".ppst")
    if not dst.exists() or dst.stat().st_size != src.stat().st_size or dst.stat().st_mtime < src.stat().st_mtime:
        shutil.copy2(src, dst)
    return dst


def get_state_savedata(st, states):
    """Return savedata snapshot directory for a state (periodic snapshot or nearest earlier)."""
    if st.get("savedata") and Path(st["savedata"]).exists():
        return Path(st["savedata"])
    # manual/early state: latest periodic snapshot at or before its time; else initial
    if st.get("savedata") and Path(st["savedata"]).exists():  # pragma: no cover
        return Path(st["savedata"])
    t = st.get("us_after") or st.get("us_before") or 0
    cands = []
    for s in states:
        if not s.get("manual") and s.get("savedata") and Path(s["savedata"]).exists():
            ts = s.get("us_after") or s.get("us_before") or 0
            if ts <= t + 1:
                cands.append((ts, Path(s["savedata"])))
    if cands:
        return max(cands)[1]
    initial = ROOT / "work" / "capture" / "initial_savedata"
    if initial.exists():
        return initial
    return None


def prepare_memstick(snapshot_dir):
    """Fresh per-run memstick: base memstick with PSP/SAVEDATA replaced by snapshot."""
    ms = AN / "run_memstick"
    if ms.exists():
        shutil.rmtree(ms)
    shutil.copytree(BASE_MEMSTICK, ms, dirs_exist_ok=True)
    sd = ms / "PSP" / "SAVEDATA"
    if sd.exists():
        shutil.rmtree(sd)
    sd.mkdir(parents=True, exist_ok=True)
    if snapshot_dir and Path(snapshot_dir).exists():
        shutil.copytree(snapshot_dir, sd, dirs_exist_ok=True)
    # no textures/caches/states
    for sub in ("PSP/TEXTURES", "PSP/SYSTEM/DUMP", "PSP/SYSTEM/CACHE", "PSP/PPSSPP_STATE"):
        p = ms / sub
        if p.exists():
            shutil.rmtree(p)
    (ms / "PSP" / "PPSSPP_STATE").mkdir(parents=True, exist_ok=True)
    return ms


def launch_headless(port, memstick, logname):
    logdir = AN / "logs"; logdir.mkdir(parents=True, exist_ok=True)
    env = dict(os.environ); env["ARGV0"] = "PPSSPPHeadless"
    cmd = [str(HEADLESS), f"--memstick={memstick}", f"--config={CONFIG}",
           f"--controlconfig={CONTROLS}", f"--debugger={port}",
           "--enable-config-bool=EnableCheats", str(ISO)]
    lf = open(logdir / logname, "a")
    proc = subprocess.Popen(cmd, cwd=str(ROOT / "ppsspp"), env=env, stdout=lf,
                            stderr=subprocess.STDOUT, start_new_session=True)
    end = time.time() + 30
    ctl = None; last = None
    while time.time() < end:
        if proc.poll() is not None:
            raise RuntimeError(f"headless exited rc={proc.returncode}")
        try:
            ctl, _ = pp.attach(port=port, timeout=2)
            break
        except Exception as e:
            last = e; time.sleep(0.2)
    if ctl is None:
        proc.terminate(); raise TimeoutError(f"debugger port {port}: {last}")
    ctl.version()
    # wait boot state complete
    end = time.time() + 60
    while time.time() < end:
        st = ctl.status()
        if st.get("game"):
            break
        time.sleep(0.1)
    try:
        ctl.call("broadcast.config.set", disallowed={"logger": True, "game": True, "input": True})
    except Exception:
        pass
    return proc, ctl, lf


def close_headless(proc, lf):
    try:
        proc.terminate()
        try: proc.wait(timeout=5)
        except Exception: proc.kill()
    finally:
        try: lf.close()
        except Exception: pass


def load_state_headless(ctl, state_path, timeout=30):
    ctl.drain()
    r = ctl.call("game.state.load", path=str(state_path), wait=True, timeout=timeout)
    st = ctl.cpu_status()
    return r, st


def dhash_png(path):
    try:
        w, h, rgb = read_png(str(path))
        gw, gh = 17, 16
        gray = []
        for y in range(gh):
            sy = min(h - 1, int((y + 0.5) * h / gh))
            for x in range(gw):
                sx = min(w - 1, int((x + 0.5) * w / gw))
                o = (sy * w + sx) * 3
                gray.append((rgb[o] * 2 + rgb[o + 1] * 5 + rgb[o + 2]) // 8)
        bits = 0
        for y in range(gh):
            for x in range(gw - 1):
                bits = (bits << 1) | (1 if gray[y * gw + x] > gray[y * gw + x + 1] else 0)
        return f"{bits:068x}"
    except Exception as e:
        return "err:" + str(e)


def stage_states(args):
    INDEX.mkdir(parents=True, exist_ok=True)
    shots = INDEX / "shots"; shots.mkdir(exist_ok=True)
    states, summ = load_session()
    out = open(INDEX / "states_index.jsonl", "w")
    for i, st in enumerate(states):
        sp = get_state_path(st)
        sd = get_state_savedata(st, states)
        ms = prepare_memstick(sd)
        proc, ctl, lf = launch_headless(PORT, ms, f"state_{st['name']}.log")
        try:
            r, cs = load_state_headless(ctl, sp)
            us = float(cs.get("us", 0)); pc = int(cs.get("pc", 0))
            ctl.run_until(50000)  # headless screenshot is black until a frame is rendered
            shot = shots / f"{st['name']}.png"
            w, h, sz = ctl.screenshot(str(shot))
            threads = []
            try:
                threads = ctl.call("hle.thread.list", timeout=15).get("threads", [])
            except Exception:
                pass
            rec = {"name": st["name"], "index": st.get("index"), "manual": bool(st.get("manual")),
                   "file": str(sp), "us": us, "pc": f"{pc:08x}", "us_recorded": st.get("us_after") or st.get("us_before"),
                   "shot": str(shot), "shot_sha256": hashlib.sha256(shot.read_bytes()).hexdigest(),
                   "w": w, "h": h, "dhash": dhash_png(shot),
                   "savedata": str(sd) if sd else None,
                   "threads": [{"id": t.get("id"), "name": t.get("name"), "priority": t.get("priority"),
                                "status": t.get("status")} for t in threads[:40]],
                   "n_threads": len(threads), "message": r.get("message")}
            out.write(json.dumps(rec) + "\n"); out.flush()
            log(f"state {st['name']}: us={us/1e6:.3f}s pc={pc:08x} shot={w}x{h} threads={len(threads)}")
        finally:
            close_headless(proc, lf)
    out.close()


def record_dump(ctl, run_us=20000, timeout=30):
    ticket = ctl.next_ticket; ctl.next_ticket += 1
    ws = ctl.ws
    ws.send_json({"event": "gpu.record.dump", "ticket": ticket})
    ws.send_json({"event": "cpu.runUntilTime", "relativeUs": run_us})
    uri = None; stepped = False
    end = time.time() + timeout
    while time.time() < end and not (uri and stepped):
        ws.sock.settimeout(max(0.1, end - time.time()))
        m = ws.recv_json()
        if m.get("ticket") == ticket:
            if m.get("event") == "error":
                raise RuntimeError(m.get("message"))
            uri = m.get("uri")
        elif m.get("event") == "cpu.stepping":
            stepped = True
        elif m.get("event") == "error" and m.get("ticket") == ticket:
            raise RuntimeError(m.get("message"))
    if uri is None:
        raise TimeoutError("gpu.record.dump no uri")
    return uri


def stage_frames(args):
    states, summ = load_session()
    idx = {}
    ip = INDEX / "states_index.jsonl"
    if ip.exists():
        for l in ip.read_text().splitlines():
            if l.strip():
                r = json.loads(l); idx[r["name"]] = r
    if args.states:
        names = [x.strip() for x in args.states.split(",") if x.strip()]
        selected = [s for s in states if s["name"] in names]
    else:
        selected = states
    FRAMES.mkdir(parents=True, exist_ok=True)
    for st in selected:
        name = st["name"]
        sp = get_state_path(st)
        sd = get_state_savedata(st, states)
        ms = prepare_memstick(sd)
        proc, ctl, lf = launch_headless(PORT, ms, f"frame_{name}.log")
        d = FRAMES / name; d.mkdir(parents=True, exist_ok=True)
        try:
            r, cs = load_state_headless(ctl, sp)
            # frames to settle, screenshot
            ctl.run_until(50000)
            st_after = ctl.cpu_status()
            shot = d / "shot.png"
            w, h, sz = ctl.screenshot(str(shot))
            uri = record_dump(ctl, run_us=50000)
            ppdmp = base64.b64decode(uri.split(",", 1)[1])
            (d / "frame.ppdmp").write_bytes(ppdmp)
            meta = {"name": name, "us": float(cs.get("us", 0)), "us_at_shot": float(st_after.get("us", 0)),
                    "pc": f"{int(cs.get('pc', 0)):08x}", "shot": str(shot), "w": w, "h": h,
                    "dhash": idx.get(name, {}).get("dhash") or dhash_png(shot),
                    "ppdmp": str(d / "frame.ppdmp"), "ppdmp_bytes": len(ppdmp),
                    "manual": bool(st.get("manual"))}
            (d / "meta.json").write_text(json.dumps(meta, indent=2))
            log(f"frame {name}: us={meta['us']/1e6:.3f}s shot={w}x{h} ppdmp={len(ppdmp)}")
        finally:
            close_headless(proc, lf)
    # index
    metas = []
    for d in sorted(FRAMES.iterdir()):
        if (d / "meta.json").exists():
            metas.append(json.loads((d / "meta.json").read_text()))
    (FRAMES / "index.json").write_text(json.dumps(metas, indent=2))


# ---------- contexts + coverage ----------

def load_existing_contexts():
    counts = collections.Counter()
    tsv = CTX_DIR / "capture.tsv"
    if tsv.exists():
        for line in tsv.read_text().splitlines():
            p = line.split("\t")
            if len(p) >= 3:
                try:
                    counts[int(p[1], 16)] += 1
                    seq = int(p[2])
                    if seq + 1 > counts.get("_seq_" + p[1], 0):
                        counts["_seq_" + p[1]] = seq + 1
                except Exception:
                    pass
    return counts


def load_base():
    raw = zlib.decompress((CTX_DIR / "_base.z").read_bytes()[8:])
    return raw[:RAM_SIZE], raw[RAM_SIZE:]


def parse_inputs_file(path):
    data = Path(path).read_bytes()
    recs = []
    pos = 0
    while pos + 17 <= len(data):
        act = data[pos]
        ts = struct.unpack_from("<Q", data, pos + 1)[0]
        recs.append((ts, act, data[pos:pos + 17]))
        pos += 17
    return recs


def make_replay_blob(records):
    return b"".join(r[2] for r in records)


def stage_capture(args):
    COV.mkdir(parents=True, exist_ok=True)
    states, summ = load_session()
    states_sorted = sorted(states, key=lambda s: (s.get("us_after") or s.get("us_before") or 0))
    first = states_sorted[0]
    # start state = earliest periodic state (s_000), not manual if earlier
    periodic = [s for s in states_sorted if not s.get("manual")]
    start_st = periodic[0] if periodic else states_sorted[0]
    sp = get_state_path(start_st)
    sd = get_state_savedata(start_st, states)
    ms = prepare_memstick(sd)

    targets = capmod.collect_targets()   # runtime_va -> (elf_va, name, src)
    target_folder = {}
    for va, (elf_va, name, src) in targets.items():
        try:
            rel = Path(src).relative_to(ROOT / "rewrite")
            folder = rel.parts[0]
        except Exception:
            folder = "?"
        target_folder[va] = folder
    existing = load_existing_contexts()
    log(f"targets={len(targets)} existing_functions={sum(1 for va,(e,n,s) in targets.items() if existing.get(e,0)>0)}")

    imports = json.loads((ROOT / "tools" / "trace" / "imports.json").read_text())
    import_by_stub = {r["stub_ram"]: r for r in imports}

    recs = parse_inputs_file(SESS / "inputs.replay")
    # replay blob: all input events (replay applies those with ts <= first ctrl read)
    blob = make_replay_blob(recs)
    end_us = max([summ.get("final_us") or 0, states_sorted[-1].get("us_after") or 0] +
                 [r[0] for r in recs[-20:]] if recs else [summ.get("final_us") or 0])
    end_us = max(end_us, (summ.get("final_us") or 0)) * 1.0 + 50_000.0
    log(f"start state={start_st['name']} end_us={end_us/1e6:.3f}s input_records={len(recs)} blob={len(blob)}")

    base_ram, base_vram = load_base() if (CTX_DIR / "_base.z").exists() else (None, None)
    if base_ram is None:
        raise SystemExit("no baseline _base.z; run capture.py or provide one")

    ctx_counts = collections.Counter()
    seen_seq = {}
    tsv_path = CTX_DIR / "capture.tsv"
    if tsv_path.exists():
        for line in tsv_path.read_text().splitlines():
            p = line.split("\t")
            if len(p) >= 3:
                try:
                    seq = int(p[2]); va = p[1]
                    ctx_counts[va] += 1
                    seen_seq[va] = max(seen_seq.get(va, 0), seq + 1)
                except Exception:
                    pass

    proc, ctl, lf = launch_headless(PORT, ms, "capture.log")
    ctx_written = 0; covered = 0; hle_covered = 0
    budget = args.context_budget
    try:
        r, cs = load_state_headless(ctl, sp)
        log(f"loaded {start_st['name']}: us={cs.get('us')} pc={cs.get('pc'):#x}")
        if blob:
            ctl.call("replay.execute", version=1, base64=base64.b64encode(blob).decode(), timeout=60)
        start_us = float(ctl.cpu_status().get("us", 0))
        target_us = max(start_us, min(end_us, start_us + (end_us - start_us)))
        # Arm all untouched targets + import stubs as halting breakpoints, first hit only.
        armed = set()
        log("arming breakpoints ...")
        t0 = time.time()
        target_iter = sorted(targets)
        if getattr(args, "limit_targets", 0):
            target_iter = target_iter[:args.limit_targets]
        for va in target_iter:
            try:
                ctl.call("cpu.breakpoint.add", address=va, log=False, enabled=True, timeout=10)
                armed.add(va)
            except Exception as e:
                log(f"bp add fail {va:08x}: {e}")
            if time.time() - t0 > 30 and len(armed) % 2000 == 0:
                log(f"  armed {len(armed)}")
        for stub in sorted(import_by_stub):
            try:
                ctl.call("cpu.breakpoint.add", address=stub, log=False, enabled=True, timeout=10)
                armed.add(stub)
            except Exception as e:
                pass
        log(f"armed {len(armed)} breakpoints in {time.time()-t0:.1f}s")
        # write contexts for missing functions, load metadata
        state_us_list = [(float(s.get("us_after") or s.get("us_before") or 0), s["name"]) for s in states_sorted]
        def route_for_us(us):
            lab = state_us_list[0][1]
            for t, n in state_us_list:
                if t <= us + 500000: lab = n
            return f"session:{lab}"
        def state_label(us):
            lab = state_us_list[0][1]
            for t, n in state_us_list:
                if t <= us + 500000: lab = n
            return lab

        def capture_context(va, us):
            nonlocal ctx_written
            elf_va, name, src = targets[va]
            ctx_counts_key = f"{elf_va:08x}"
            if ctx_counts[ctx_counts_key] > 0 or ctx_written >= budget:
                return False
            # read regs + memory
            allr = ctl.all_regs()
            gpr, hi, lo, pc, fpr, vfpu = capmod.parse_regs(allr)
            if not pc: pc = 0
            try:
                fcr31 = int(ctl.call("cpu.getReg", name="fcr31").get("uintValue", 0)) & 0xFFFFFFFF
            except Exception:
                fcr31 = 0
            tid = -1; tname = ""
            try:
                for th in ctl.call("hle.thread.list", timeout=15).get("threads", []):
                    if th.get("isCurrent"):
                        tid = int(th.get("id", -1)); tname = th.get("name") or ""; break
            except Exception:
                pass
            user_ram = pp.read_range(ctl, USER_RAM, 0x01800000, chunk=0x400000)
            vram = pp.read_range(ctl, VRAM_BASE, VRAM_SIZE, chunk=0x200000)
            ram_img = b"\0" * (USER_RAM - 0x08000000) + user_ram
            pages = []
            hasher = hashlib.sha256()
            args = tuple(gpr[4:8])
            hasher.update(struct.pack("<4I", *args))
            for region, cur, base, npages in ((0, ram_img, base_ram, RAM_SIZE // PAGE),
                                              (1, vram, base_vram, VRAM_SIZE // PAGE)):
                for i in range(npages):
                    off = i * PAGE
                    block = cur[off:off + PAGE]
                    if block != base[off:off + PAGE]:
                        hasher.update(struct.pack("<II", region, i)); hasher.update(block)
                        pages.append((region, i, block))
            h = hasher.hexdigest()
            seq = seen_seq.get(ctx_counts_key, 0)
            header = capmod.pack_header(elf_va, gpr, hi, lo, pc, fpr, vfpu, capmod.VFPU_CTRL_DEFAULT, fcr31, tid, tname)
            payload = bytearray(header)
            payload += struct.pack("<I", len(pages))
            for region, idx, block in pages:
                payload += struct.pack("<II", region, idx) + block
            out_dir = CTX_DIR / f"{elf_va:08x}"
            out_dir.mkdir(parents=True, exist_ok=True)
            path = out_dir / f"{seq}.bin"
            path.write_bytes(b"GTDCTX01" + zlib.compress(bytes(payload), 6))
            seen_seq[ctx_counts_key] = seq + 1
            ctx_counts[ctx_counts_key] += 1
            ctx_written += 1
            with open(tsv_path, "a") as f:
                f.write("\t".join(["session", f"{elf_va:08x}", str(seq), str(len(pages)),
                                   f"{args[0]:08x}:{args[1]:08x}:{args[2]:08x}:{args[3]:08x}",
                                   h[:16], f"work/diff/ctx_ppsspp/{elf_va:08x}/{seq}.bin"]) + "\n")
                f.flush()
            return True

        # coverage structures
        cov_rows = {}
        hle_rows = {}
        reached_set = set()
        armed_local = set(armed)
        # run loop
        chunk = args.max_chunk_us
        if args.test_end_us:
            end_us = min(end_us, start_us + args.test_end_us)
        cur_us = start_us
        iterations = 0
        def wait_stepping(timeout=90):
            for i, x in enumerate(ctl.pending):
                if x.get("event") == "cpu.stepping":
                    return ctl.pending.pop(i)
            ws = ctl.ws
            end = time.time() + timeout
            while time.time() < end:
                ws.sock.settimeout(max(1.0, end - time.time()))
                m = ws.recv_json()
                ev = m.get("event")
                if ev == "cpu.stepping":
                    return m
                if ev == "error" and not m.get("ticket"):
                    log(f"recv error: {m}")
                # ignore breakpoint.hit / log / other broadcasts
            raise TimeoutError("wait_stepping timed out")
        log(f"run loop start cur={cur_us/1e6:.3f}s end={end_us/1e6:.3f}s chunk={chunk/1e6:.1f}s")
        ctl.pending.clear()
        while cur_us < end_us - 2000:
            nxt = min(cur_us + chunk, end_us)
            ctl.call("cpu.runUntilTime", us=float(nxt), timeout=15)
            while True:
                m = wait_stepping(timeout=90)
                hit = m.get("hit")
                us = cur_us
                if hit and hit.get("kind") == "exec":
                    addr = int(hit.get("address") or hit.get("pc") or 0)
                    if addr in targets:
                        reached_set.add(addr)
                        covered += 1
                        cov_rows[addr] = {"first_us": us, "state": state_label(us)}
                        elf_va = targets[addr][0]
                        key = f"{elf_va:08x}"
                        if ctx_counts[key] == 0 and ctx_written < budget and not args.no_contexts and us >= args.min_context_us:
                            try:
                                ok = capture_context(addr, us)
                                if ok:
                                    log(f"ctx {key} {targets[addr][1]} us={us/1e6:.2f}s total={ctx_written}")
                            except Exception as e:
                                log(f"ctx fail {key}: {e}")
                        try:
                            ctl.call("cpu.breakpoint.update", address=addr, enabled=False, log=False, condition="", timeout=15)
                        except Exception as e:
                            log(f"bp disable fail {addr:08x}: {e}")
                    elif addr in import_by_stub:
                        rec = import_by_stub[addr]
                        if addr not in hle_rows:
                            hle_covered += 1
                            hle_rows[addr] = {"first_us": us, "state": state_label(us), "name": rec["name"], "lib": rec["lib"], "nid": rec["nid_hex"]}
                        try:
                            ctl.call("cpu.breakpoint.update", address=addr, enabled=False, log=False, condition="", timeout=15)
                        except Exception:
                            pass
                    else:
                        try:
                            ctl.call("cpu.breakpoint.update", address=addr, enabled=False, log=False, condition="", timeout=15)
                        except Exception:
                            pass
                    cur_us = us
                    if us >= nxt - 1000:
                        break
                    ctl.call("cpu.runUntilTime", us=float(nxt), timeout=15)
                    continue
                else:
                    cur_us = float(ctl.cpu_status().get("us", cur_us))
                    us = cur_us
                    break
            iterations += 1
            prog = {"cur_us": cur_us, "end_us": end_us, "covered": covered,
                    "ctx": ctx_written, "hle": hle_covered, "iterations": iterations}
            (COV / "progress.json").write_text(json.dumps(prog))
            log(f"progress {cur_us/1e6:.1f}/{end_us/1e6:.1f}s covered={covered} ctx={ctx_written} hle={hle_covered}")
        log(f"replay loop done: us={cur_us/1e6:.1f}s covered={covered} contexts={ctx_written} hle={hle_covered}")
    finally:
        close_headless(proc, lf)

    # write coverage
    with open(COV / "targets.tsv", "w") as f:
        f.write("elf_va\truntime_va\tname\tfolder\treached\tfirst_us\tstate\texisting_contexts\tnew_context\n")
        target_iter = sorted(targets)
        if getattr(args, "limit_targets", 0):
            target_iter = target_iter[:args.limit_targets]
        for va in target_iter:
            elf_va, name, src = targets[va]
            row = cov_rows.get(va)
            reached = 1 if va in reached_set else 0
            key = f"{elf_va:08x}"
            f.write("\t".join([f"{elf_va:08x}", f"{va:08x}", name, target_folder.get(va, "?"),
                               str(reached), f"{row['first_us']:.0f}" if row else "",
                               row["state"] if row else "", str(existing.get(elf_va, 0)),
                               "1" if ctx_counts[key] > existing.get(elf_va, 0) else "0"]) + "\n")
    with open(COV / "hle_imports.tsv", "w") as f:
        f.write("stub_ram\tlib\tnid\tname\treached\tfirst_us\tstate\n")
        for stub in sorted(import_by_stub):
            rec = import_by_stub[stub]; row = hle_rows.get(stub)
            f.write("\t".join([f"{stub:08x}", rec["lib"], rec["nid_hex"], rec["name"],
                               "1" if row else "0", f"{row['first_us']:.0f}" if row else "",
                               row["state"] if row else ""]) + "\n")
    # subsystem summary
    by_folder = collections.defaultdict(lambda: [0, 0, 0])  # total, reached, newctx
    for va, (elf_va, name, src) in targets.items():
        fo = target_folder.get(va, "?")
        by_folder[fo][0] += 1
        if va in reached_set:
            by_folder[fo][1] += 1
        key = f"{elf_va:08x}"
        if ctx_counts[key] > existing.get(elf_va, 0):
            by_folder[fo][2] += 1
    summ_cov = {"targets": len(targets), "reached": len(reached_set),
                "existing_context_functions": sum(1 for va, (e, n, s) in targets.items() if existing.get(e, 0) > 0),
                "new_contexts": ctx_written, "hle_imports_total": len(import_by_stub), "hle_imports_reached": hle_covered,
                "start_us": start_us, "end_us": cur_us, "by_folder": {k: {"targets": v[0], "reached": v[1], "new_contexts": v[2]} for k, v in sorted(by_folder.items())}}
    (COV / "summary.json").write_text(json.dumps(summ_cov, indent=2))
    log(f"coverage summary: {json.dumps(summ_cov['by_folder'])[:400]} ...")
    log(f"targets reached {len(reached_set)}/{len(targets)}, new contexts {ctx_written}, HLE imports {hle_covered}/{len(import_by_stub)}")


def main():
    global PORT
    ap = argparse.ArgumentParser()
    ap.add_argument("stage", choices=["states", "frames", "capture"])
    ap.add_argument("--states", default=None, help="comma list for frames")
    ap.add_argument("--context-budget", type=int, default=2500)
    ap.add_argument("--no-contexts", action="store_true")
    ap.add_argument("--min-context-us", type=int, default=0)
    ap.add_argument("--max-chunk-us", type=int, default=20_000_000)
    ap.add_argument("--test-end-us", type=int, default=0)
    ap.add_argument("--limit-targets", type=int, default=0)
    ap.add_argument("--port", type=int, default=PORT)
    ap.add_argument("--session-dir", default="")
    args = ap.parse_args()
    PORT = args.port
    if args.session_dir:
        global SESS, AN, INDEX, FRAMES, COV
        SESS = Path(args.session_dir).resolve(); AN = SESS / "analysis"; INDEX = SESS / "index"; FRAMES = SESS / "frames"; COV = SESS / "coverage"
    if args.stage == "states":
        stage_states(args)
    elif args.stage == "frames":
        stage_frames(args)
    elif args.stage == "capture":
        stage_capture(args)

if __name__ == "__main__":
    main()
