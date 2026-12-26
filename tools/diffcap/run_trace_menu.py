#!/usr/bin/env python3
"""Run tools/trace/trace_ppsspp.py --segment title_to_menu with the repo config/memstick
(exact previous setup) but stdout log discarded (avoids a 250 MB ppsspp.log slowing it)."""
import os, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools" / "trace"))
sys.path.insert(0, str(ROOT / "tools" / "ppsspp"))
import ppsspp_ctl as pp
import trace_ppsspp as t
pp._open_log = lambda: open(os.devnull, "w")
t.main()
