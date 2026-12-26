#!/usr/bin/env python3
"""Write title/menu thread lists (names, ids, priorities, status) for M2Trace, matching
the title_to_menu trace setup: repo ppsspp config/memstick, ppsspp/states/title.ppst,
Start held 150 ms, 21.2 s emulated to the menu."""
import json, os, subprocess, sys, time
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools" / "ppsspp"))
import ppsspp_ctl as pp

PORT = 40132
OUT = ROOT / "work" / "capture" / "traces" / "title_to_menu_threads.txt"

def main():
    env = dict(os.environ); env["ARGV0"] = "PPSSPPHeadless"
    logdir = ROOT / "work" / "capture" / "traces"; logdir.mkdir(parents=True, exist_ok=True)
    lf = open(logdir / "threads_ppsspp.log", "a")
    cmd = [str(ROOT / "ppsspp" / "AppDir" / "bin" / "PPSSPPHeadless"),
           f"--memstick={ROOT / 'ppsspp' / 'memstick'}",
           f"--config={ROOT / 'ppsspp' / 'config' / 'ppsspp.ini'}",
           f"--controlconfig={ROOT / 'ppsspp' / 'config' / 'controls.ini'}",
           f"--debugger={PORT}", "--enable-config-bool=EnableCheats",
           "-l", str(ROOT / "ISO" / "Gran Turismo.iso")]
    proc = subprocess.Popen(cmd, cwd=str(ROOT / "ppsspp"), env=env, stdout=lf,
                            stderr=subprocess.STDOUT, start_new_session=True)
    try:
        ctl = None; end = time.time() + 30
        while time.time() < end and ctl is None:
            try: ctl, _ = pp.attach(port=PORT, timeout=2)
            except Exception: time.sleep(0.2)
        if ctl is None: raise SystemExit("no debugger")
        ctl.version()
        end = time.time() + 30
        while time.time() < end and not ctl.status().get("game"): time.sleep(0.1)
        ctl.load_state(str(ROOT / "ppsspp" / "states" / "title.ppst"))
        st0 = ctl.cpu_status()
        def threads():
            r = ctl.call("hle.thread.list", timeout=15)
            rows = []
            for t in r.get("threads", []):
                rows.append({k: t.get(k) for k in ("id", "name", "priority", "status", "waitType", "waitId", "stackSize", "isCurrent")})
            return r, rows
        r_title, rows_title = threads()
        # menu
        ctl.buttons_send({"start": True})
        ctl.run_until(150000)
        ctl.buttons_send({"start": False})
        ctl.run_until(21200000 - 150000)
        st1 = ctl.cpu_status()
        r_menu, rows_menu = threads()
        def fmt(title, st, rows):
            lines = [f"== {title} ==", f"us={st.get('us')} pc={st.get('pc')!r} stepping={st.get('stepping')}", f"threads={len(rows)}"]
            for t in sorted(rows, key=lambda x: (x.get("priority") or 999, x.get("id") or 0)):
                lines.append(f"  id={t.get('id')} prio={t.get('priority')} status={t.get('status')} waitType={t.get('waitType')} waitId={t.get('waitId')} name={t.get('name')!r} current={t.get('isCurrent')}")
            return "\n".join(lines) + "\n"
        with open(OUT, "w") as f:
            f.write("Gran Turismo PSP UCES01245 v2.00 - PPSSPP v2.0 title->menu thread lists\n")
            f.write("Setup: repo ppsspp memstick+config, state ppsspp/states/title.ppst, Start held 150 ms, then run to 21.2 s.\n\n")
            f.write(fmt("title checkpoint", st0, rows_title))
            f.write("\n")
            f.write(fmt("menu checkpoint (21.2 s)", st1, rows_menu))
            f.write("\nRAW title hle.thread.list:\n" + json.dumps(r_title, indent=2) + "\n")
            f.write("\nRAW menu hle.thread.list:\n" + json.dumps(r_menu, indent=2) + "\n")
        print(f"wrote {OUT}: title {len(rows_title)} threads, menu {len(rows_menu)} threads, us {st1.get('us')}")
    finally:
        try: proc.terminate(); proc.wait(timeout=5)
        except Exception: proc.kill()
        lf.close()
if __name__ == "__main__": main()
