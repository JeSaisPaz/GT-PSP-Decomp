#!/usr/bin/env python3
"""Streaming per-thread HLE trace diff for multi-GB traces.

Same semantics as `diff_trace.py --mode per-thread` (thread identity by
thread_name, UID mapping per thread, masks/strs/argc, return compare), without
loading the whole traces into memory. Stops at the first per-thread divergence
and prints the previous calls of that thread on both sides plus the thread's
sequence numbers/timestamps.
"""
import argparse, json, sys
from collections import defaultdict, deque
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools" / "trace"))
import diff_trace as dt  # noqa: E402

DEFAULT_CONFIG = ROOT / "tools" / "trace" / "masks.json"


class UidMapper:
    """Incremental copy of diff_trace.map_uids(per_thread=True)."""

    def __init__(self):
        self.maps = {}
        self.local = {}

    def bind(self, kind, raw, owner="kernel"):
        if not isinstance(raw, int) or raw < 0 or raw >= 0x80000000:
            return raw
        m = self.maps.setdefault(kind, {})
        if raw not in m:
            key = (kind, owner)
            idx = self.local.get(key, 0)
            self.local[key] = idx + 1
            m[raw] = "%s:%s:%d" % (kind, owner, idx)
        return m[raw]

    def lookup(self, kind, raw, owner="kernel"):
        if not isinstance(raw, int) or raw >= 0x80000000:
            return raw
        if raw <= 0:
            return raw
        m = self.maps.get(kind)
        if m and raw in m:
            return m[raw]
        return self.bind(kind, raw, "kernel")

    def transform(self, c):
        owner = c.get("_tkey") or "kernel"
        tid = c.get("thread")
        if isinstance(tid, int) and tid >= 0:
            self.bind("thread", tid, owner)
        args = list(c.get("args") or [])
        mapped = list(args)
        for idx, kind in dt.UID_ARGS.get(c.get("name"), ()):
            if 0 <= idx < len(mapped):
                mapped[idx] = self.lookup(kind, mapped[idx], owner=owner)
        c["_uid_args"] = mapped
        ret = c.get("ret")
        name = c.get("name")
        kind = dt.creator_kind(name)
        if isinstance(ret, int):
            if kind and 0 < ret < 0x80000000:
                c["_uid_ret"] = self.bind(kind, ret, owner)
            elif name in dt.UID_RETURN:
                c["_uid_ret"] = self.lookup(dt.UID_RETURN[name], ret, owner=owner)
            else:
                c["_uid_ret"] = ret
        else:
            c["_uid_ret"] = ret


def thread_key(c):
    name = c.get("thread_name")
    return name if name and name not in ("root", "module_start") else "root"


def normalise(c, mapper, cfg):
    tkey = thread_key(c)
    c["_tkey"] = tkey
    mapper.transform(c)
    args = list(c["_uid_args"])
    for key, value in (c.get("strs") or {}).items():
        idx = int(key)
        if 0 <= idx < len(args):
            args[idx] = ("str", value)
    masks = cfg.get("arg_masks", {})
    for key in (c.get("nid"), c.get("name")):
        for idx in masks.get(key, ()):
            if 0 <= idx < len(args):
                args[idx] = None
    argc_map = cfg.get("argc", {})
    argc = argc_map.get(c.get("nid"))
    if argc is None:
        argc = argc_map.get(c.get("name"))
    if argc is not None:
        args = args[:argc]
    key = (tkey, c.get("lib"), c.get("nid"), c.get("name"), tuple(args))
    return tkey, key


def find_state_seq(path, name):
    """Return the seq of a named state record (equivalent to the next call seq)."""
    with open(path, encoding="utf-8") as f:
        for line in f:
            if '"state"' not in line:
                continue
            try:
                c = json.loads(line)
            except ValueError:
                continue
            if c.get("type") == "state" and c.get("name") == name:
                return int(c.get("seq", 0))
    raise SystemExit("state %r not found in %s" % (name, path))


def iter_calls(path, start_seq=None):
    with open(path, encoding="utf-8") as f:
        for line in f:
            if len(line) < 12 or '"call"' not in line:
                continue
            try:
                c = json.loads(line)
            except ValueError:
                continue  # truncated tail from a killed run
            if c.get("type") == "call":
                if start_seq is not None and int(c.get("seq", 0)) < start_seq:
                    continue
                yield c


def compare(ref_path, got_path, cfg, ctx, max_lag, extra_ignore=(), extra_ignore_ret=(),
            extra_ignore_threads=(), ref_start_seq=None, got_start_seq=None,
            align_prefix=0):
    ignore = set(cfg.get("ignore_calls", [])) | set(extra_ignore)
    ignore_ret = set(cfg.get("ret_ignore", [])) | set(extra_ignore_ret)
    ignore_threads = set(extra_ignore_threads)
    rmapper, gmapper = UidMapper(), UidMapper()
    rq, gq = defaultdict(deque), defaultdict(deque)
    rhist, ghist = defaultdict(deque), defaultdict(deque)  # compared calls, for context
    rgen = iter_calls(ref_path, ref_start_seq)
    ggen = iter_calls(got_path, got_start_seq)
    rdone = gdone = False
    matched = 0
    matched_threads = set()
    aligned_threads = set()
    lag_reported = set()

    def push(c, mapper, q):
        if c.get("name") in ignore:
            return
        tkey, key = normalise(c, mapper, cfg)
        if tkey in ignore_threads:
            return
        q[tkey].append((key, c))

    def check(tkey):
        nonlocal matched
        if (align_prefix > 0 and tkey not in matched_threads
                and tkey not in aligned_threads and rq[tkey] and gq[tkey]
                and rq[tkey][0][0] != gq[tkey][0][0]):
            # Segment starts rarely hit the same mid-loop phase on every
            # asynchronous thread. Skip each side's unmatched leading prefix
            # once, syncing on two consecutive matching calls when possible.
            rl, gl = list(rq[tkey]), list(gq[tkey])
            rlim, glim = min(len(rl), align_prefix), min(len(gl), align_prefix)
            found = None
            for i in range(rlim):
                for j in range(glim):
                    if rl[i][0] != gl[j][0]:
                        continue
                    # Prefer a 2-call consecutive match so one-call loops
                    # don't align at a random repetition.
                    ok = True
                    if i + 1 < len(rl) and j + 1 < len(gl):
                        ok = rl[i + 1][0] == gl[j + 1][0]
                    if ok:
                        score = i + j
                        if found is None or score < found[0]:
                            found = (score, i, j)
            # If both queues are full enough to have searched, or one side
            # ended (handled by caller), and nothing matched, fall through.
            if found is None and (len(rl) >= align_prefix and len(gl) >= align_prefix):
                aligned_threads.add(tkey)
            elif found is not None:
                _, i, j = found
                aligned_threads.add(tkey)
                for _ in range(i):
                    rq[tkey].popleft()
                for _ in range(j):
                    gq[tkey].popleft()
                print("ALIGN thread %s: skipped ref %d got %d leading calls"
                      % (tkey, i, j))
            elif found is None:
                return None
        while rq[tkey] and gq[tkey]:
            (rk, rc) = rq[tkey].popleft()
            (gk, gc) = gq[tkey].popleft()
            matched += 1
            matched_threads.add(tkey)
            bad = "call" if rk != gk else None
            if bad is None and not (rc.get("name") in ignore_ret):
                ra, rb = rc.get("_uid_ret"), gc.get("_uid_ret")
                if ra is not None and rb is not None and ra != rb:
                    bad = "ret"
            if bad:
                return (tkey, rc, gc, rk, gk, bad, len(rq[tkey]), len(gq[tkey]),
                        list(rhist[tkey]), list(ghist[tkey]), list(rq[tkey]), list(gq[tkey]))
            rhist[tkey].append(rc)
            ghist[tkey].append(gc)
            if len(rhist[tkey]) > 64:
                rhist[tkey].popleft()
                ghist[tkey].popleft()
        return None

    while not (rdone and gdone):
        if not rdone:
            try:
                push(next(rgen), rmapper, rq)
            except StopIteration:
                rdone = True
        if not gdone:
            try:
                push(next(ggen), gmapper, gq)
            except StopIteration:
                gdone = True
        for tkey in set(rq) | set(gq):
            if not rq[tkey] or not gq[tkey]:
                continue
            div = check(tkey)
            if div is not None:
                return report(div, ctx, matched)
            if (tkey not in lag_reported and len(rq[tkey]) > max_lag):
                lag_reported.add(tkey)
                rk, rc = rq[tkey][0]
                print("LAG on thread %s: %d pending ref calls, %d pending got calls; ref next: %s"
                      % (tkey, len(rq[tkey]), len(gq[tkey]), dt.fmt_call(rc)))
    # end of files: matched threads with unequal lengths / unmatched calls
    for tkey in sorted(set(rq) | set(gq)):
        if rq[tkey] or gq[tkey]:
            rc = rq[tkey][0][1] if rq[tkey] else None
            gc = gq[tkey][0][1] if gq[tkey] else None
            print("END DIVERGENCE thread %s: pending ref %d, got %d" %
                  (tkey, len(rq[tkey]), len(gq[tkey])))
            if rc is not None:
                print("  - ref " + dt.fmt_call(rc))
            if gc is not None:
                print("  + got " + dt.fmt_call(gc))
            if not rq[tkey] or not gq[tkey]:
                continue
    print("stream match: %d compared calls, no divergence" % matched)
    return 0


def report(div, ctx, matched):
    (tkey, rc, gc, rk, gk, bad, rpend, gpend,
     rhist, ghist, rnext, gnext) = div
    kind = "return" if bad == "ret" else "call"
    print("PER-THREAD DIVERGENCE in thread %s after %d matched calls (%s)" % (tkey, matched, kind))
    if bad == "ret":
        print("  return ref=%r got=%r" % (rc.get("_uid_ret"), gc.get("_uid_ret")))
    else:
        print("  ref key=%r" % (rk,))
        print("  got key=%r" % (gk,))
    print("  - REF " + dt.fmt_call(rc))
    print("  + GOT " + dt.fmt_call(gc))
    print("  thread call index: ref=%s got=%s" % (rc.get("seq"), gc.get("seq")))
    print("  previous matched REF calls of %s:" % tkey)
    for c in rhist[-ctx:]:
        print("    " + dt.fmt_call(c))
    print("  previous matched GOT calls of %s:" % tkey)
    for c in ghist[-ctx:]:
        print("    " + dt.fmt_call(c))
    print("  pending: ref=%d got=%d" % (rpend, gpend))
    if rnext:
        print("  next ref calls of %s:" % tkey)
        for _, c in rnext[:ctx]:
            print("    ~ " + dt.fmt_call(c))
    return 1


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("ref")
    ap.add_argument("got")
    ap.add_argument("--config", default=str(DEFAULT_CONFIG))
    ap.add_argument("--context", type=int, default=8)
    ap.add_argument("--max-lag", type=int, default=20000)
    ap.add_argument("--ignore-call", default="", help="comma-separated call names dropped from both traces")
    ap.add_argument("--ignore-ret", default="", help="comma-separated call names whose return values are not compared")
    ap.add_argument("--ignore-thread", default="", help="comma-separated thread names skipped in both traces")
    ap.add_argument("--ref-start-seq", type=int, default=None, help="start comparing ref calls from this seq")
    ap.add_argument("--got-start-seq", type=int, default=None, help="start comparing got calls from this seq")
    ap.add_argument("--ref-start-state", default=None, help="start comparing ref calls at named state")
    ap.add_argument("--got-start-state", default=None, help="start comparing got calls at named state")
    ap.add_argument("--align-prefix", type=int, default=0,
                    help="per-thread: search this many leading calls to sync an unmatched segment start")
    args = ap.parse_args()
    cfg = dt.load_config(args.config)
    ref_start = args.ref_start_seq
    got_start = args.got_start_seq
    if args.ref_start_state is not None:
        ref_start = find_state_seq(args.ref, args.ref_start_state)
    if args.got_start_state is not None:
        got_start = find_state_seq(args.got, args.got_start_state)
    return compare(args.ref, args.got, cfg, args.context, args.max_lag,
                   [s for s in args.ignore_call.split(",") if s],
                   [s for s in args.ignore_ret.split(",") if s],
                   [s for s in args.ignore_thread.split(",") if s],
                   ref_start_seq=ref_start, got_start_seq=got_start,
                   align_prefix=args.align_prefix)


if __name__ == "__main__":
    sys.exit(main())
