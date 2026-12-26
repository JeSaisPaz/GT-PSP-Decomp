#!/usr/bin/env python3
"""PSPLink driver for the PGF font probe.

usage:
  run.py dump   # copy the owner's own flash0:/font/*.pgf to work/psp-fonts (local-only)
  run.py ref    # record sceLibFont reference outputs to work/font-ref (local-only)
"""
import argparse
import os
import shutil
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
PSPDEV = os.environ.get("RELEAN_PSPDEV", os.path.expanduser("~/pspdev"))
PSPSH = PSPDEV + "/bin/pspsh"
PSPTESTS = os.path.expanduser("~/psptests")
HDIR = PSPTESTS + "/gtfont"


def psp(cmd, timeout=60):
    return subprocess.run([PSPSH, "-n", "-e", cmd], capture_output=True, text=True,
                          timeout=timeout, cwd=PSPTESTS)


def ensure_prx():
    prx = os.path.join(HERE, "psp", "fontprobe.prx")
    src = os.path.join(HERE, "psp", "main.c")
    if os.path.exists(prx) and os.path.getmtime(prx) >= os.path.getmtime(src):
        return
    env = dict(os.environ, PSPDEV=PSPDEV, PATH=PSPDEV + "/bin:" + os.environ["PATH"])
    subprocess.check_call(["make"], cwd=os.path.join(HERE, "psp"), env=env)


def ensure_font_lib():
    """Load and start the game's own LIBFONT.PRX (from the extracted disc) so
    the probe's sceLibFont imports resolve on this PSP firmware."""
    r = psp("modlist", timeout=15)
    for line in r.stdout.splitlines():
        if "Name: sceFont_Library" in line and "sceFont_Library_HV" not in line:
            uid = line.split()[1].rstrip(",")
            psp("modstart %s" % uid, timeout=15)
            return uid
    src = os.path.join(ROOT, "extracted", "iso", "PSP_GAME", "USRDIR", "MODULE",
                       "LIBFONT.PRX")
    dst = HDIR + "/LIBFONT.PRX"
    if not os.path.exists(src):
        raise SystemExit("missing extracted LIBFONT.PRX: " + src)
    shutil.copy(src, dst)
    r = psp("modload host0:/gtfont/LIBFONT.PRX", timeout=20)
    print("modload:", r.stdout.strip(), r.stderr.strip())
    uid = None
    for line in r.stdout.splitlines():
        if "Name: sceFont_Library" in line:
            uid = line.split("UID:")[1].split()[0]
    if not uid:
        raise SystemExit("failed to load LIBFONT.PRX: " + r.stdout + r.stderr)
    r2 = psp("modstart %s" % uid, timeout=20)
    print("modstart:", r2.stdout.strip(), r2.stderr.strip())
    return uid


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("mode", choices=["dump", "ref"])
    args = ap.parse_args()
    ensure_prx()
    os.makedirs(HDIR + "/fonts", exist_ok=True)
    shutil.copy(os.path.join(HERE, "psp", "fontprobe.prx"), HDIR + "/fontprobe.prx")
    ensure_font_lib()

    if args.mode == "dump":
        for f in ("dump.log",):
            p = os.path.join(HDIR, f)
            if os.path.exists(p):
                os.remove(p)
        r = psp("./gtfont/fontprobe.prx dump", timeout=90)
        print("pspsh rc", r.returncode, r.stdout.strip(), r.stderr.strip())
        log = os.path.join(HDIR, "dump.log")
        t0 = time.time()
        while time.time() - t0 < 120:
            if os.path.exists(log) and "done " in open(log, errors="replace").read():
                break
            time.sleep(0.25)
        if os.path.exists(log):
            print(open(log).read())
        out = os.path.join(ROOT, "work", "psp-fonts")
        os.makedirs(out, exist_ok=True)
        for name in sorted(os.listdir(HDIR + "/fonts")):
            if name.endswith(".pgf"):
                shutil.copy(os.path.join(HDIR, "fonts", name), os.path.join(out, name))
                print("->", name, os.path.getsize(os.path.join(out, name)))
        return 0

    for f in ("ref.bin", "alloc.log"):
        p = os.path.join(HDIR, f)
        if os.path.exists(p):
            os.remove(p)
    r = psp("./gtfont/fontprobe.prx ref", timeout=240)
    print("pspsh rc", r.returncode, r.stdout.strip(), r.stderr.strip())
    alloc = os.path.join(HDIR, "alloc.log")
    refp = os.path.join(HDIR, "ref.bin")
    t0 = time.time()
    last = -1
    while time.time() - t0 < 240:
        if os.path.exists(alloc) and os.path.exists(refp):
            sz = (os.path.getsize(alloc), os.path.getsize(refp))
            if sz == last and sz[0] > 0:
                break
            last = sz
        time.sleep(0.5)
    out = os.path.join(ROOT, "work", "font-ref")
    os.makedirs(out, exist_ok=True)
    for f in ("ref.bin", "alloc.log"):
        src = os.path.join(HDIR, f)
        if os.path.exists(src):
            shutil.copy(src, os.path.join(out, f))
            print("->", f, os.path.getsize(src))
        else:
            print("MISSING", src)
    return 0


if __name__ == "__main__":
    sys.exit(main())
