#!/usr/bin/env python3
"""Diff two HLE call traces (JSONL).

Aligns calls by (thread, library, NID, name, args) after applying masks.json
(ignored calls, masked args), then reports the first divergence with context.
State hashes at named checkpoints are compared separately.
Exit codes: 0 match, 1 divergence, 2 usage/parse error.
"""
import argparse, json, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
DEFAULT_CONFIG = ROOT / "tools" / "trace" / "masks.json"

SYNC_THREAD_NAMES = {
    "sceKernelCreateThread", "sceKernelStartThread", "sceKernelExitThread",
    "sceKernelExitDeleteThread", "sceKernelDeleteThread", "sceKernelTerminateThread",
    "sceKernelTerminateDeleteThread", "sceKernelWaitThreadEnd", "sceKernelSuspendThread",
    "sceKernelResumeThread", "sceKernelReleaseWaitThread", "sceKernelDelayThread",
    "sceKernelDelayThreadCB", "sceKernelSleepThread", "sceKernelSleepThreadCB",
    "sceKernelWakeupThread", "sceKernelCancelWakeupThread",
}
SYNC_KERNEL_PARTS = ("Sema", "EventFlag", "Mutex", "LwMutex")


def is_sync_call(name):
    if not name:
        return False
    if name in SYNC_THREAD_NAMES:
        return True
    return name.startswith("sceKernel") and any(part in name for part in SYNC_KERNEL_PARTS)


def load_trace(path):
    calls = []
    states = {}
    header = None
    with open(path, encoding="utf-8") as f:
        for lineno, line in enumerate(f, 1):
            line = line.strip()
            if not line:
                continue
            try:
                rec = json.loads(line)
            except json.JSONDecodeError as exc:
                raise ValueError(f"{path}:{lineno}: bad JSON: {exc}") from exc
            kind = rec.get("type")
            if kind == "header" and header is None:
                header = rec
            elif kind == "call":
                calls.append(rec)
            elif kind == "state":
                states[rec.get("name")] = rec
    return header, calls, states


def call_key(c, cfg):
    args = list(c.get("_uid_args", c.get("args") or []))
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
    thread = c.get("_tkey")
    if thread is None:
        tname = c.get("thread_name")
        thread = tname if tname else "id:%s" % (c.get("thread"),)
    return (thread, c.get("lib"), c.get("nid"), c.get("name"), tuple(args))


UID_CREATE = {
    "sceKernelCreateThread": "thread",
    "sceKernelCreateSema": "sema",
    "sceKernelCreateMutex": "mutex",
    "sceKernelCreateLwMutex": "lwmutex",
    "sceKernelCreateEventFlag": "eventflag",
    "sceKernelCreateCallback": "callback",
    "sceKernelCreateMsgPipe": "msgpipe",
    "sceKernelCreateFpl": "fpl",
    "sceKernelSetAlarm": "alarm",
    "sceKernelAllocPartitionMemory": "memory",
    "SysMemUserForUser_0xfe707fdf": "memblk",
    "sceKernelLoadModule": "module",
    "sceKernelLoadModuleMs": "module",
    "sceKernelLoadModuleByID": "module",
    "sceIoOpen": "file",
    "sceIoDopen": "file",
}

UID_RETURN = {
    "sceKernelGetThreadId": "thread",
    "sceKernelGetModuleId": "module",
    "sceKernelGetModuleIdByAddress": "module",
    # Start/Unload return their module UID argument (opaque handle).
    "sceKernelStartModule": "module",
    "sceKernelUnloadModule": "module",
}

UID_ARGS = {
    "sceKernelWakeupThread": ((0, "thread"),),
    "sceKernelStartThread": ((0, "thread"),),
    "sceKernelWaitThreadEnd": ((0, "thread"),),
    "sceKernelTerminateDeleteThread": ((0, "thread"),),
    "sceKernelChangeThreadPriority": ((0, "thread"),),
    "sceKernelResumeThread": ((0, "thread"),),
    "sceKernelSuspendThread": ((0, "thread"),),
    "sceKernelReferThreadStatus": ((0, "thread"),),
    "sceKernelGetThreadStackFreeSize": ((0, "thread"),),
    "sceKernelDeleteThread": ((0, "thread"),),
    "sceKernelDeleteSema": ((0, "sema"),),
    "sceKernelSignalSema": ((0, "sema"),),
    "sceKernelWaitSema": ((0, "sema"),),
    "sceKernelDeleteEventFlag": ((0, "eventflag"),),
    "sceKernelSetEventFlag": ((0, "eventflag"),),
    "sceKernelWaitEventFlag": ((0, "eventflag"),),
    "sceKernelDeleteCallback": ((0, "callback"),),
    "sceKernelRegisterExitCallback": ((0, "callback"),),
    "scePowerRegisterCallback": ((1, "callback"),),
    "sceUmdRegisterUMDCallBack": ((0, "callback"),),
    "sceUmdUnRegisterUMDCallBack": ((0, "callback"),),
    "sceKernelDeleteMutex": ((0, "mutex"),),
    "sceKernelUnlockMutex": ((0, "mutex"),),
    "sceKernelLockMutex": ((0, "mutex"),),
    "sceKernelDeleteFpl": ((0, "fpl"),),
    "sceKernelTryAllocateFpl": ((0, "fpl"),),
    "sceKernelCancelAlarm": ((0, "alarm"),),
    "sceKernelFreePartitionMemory": ((0, "memory"),),
    "sceKernelGetBlockHeadAddr": ((0, "memory"),),
    "SysMemUserForUser_0x50f61d8a": ((0, "memblk"),),
    "SysMemUserForUser_0xdb83a952": ((0, "memblk"),),
    "sceKernelStartModule": ((0, "module"),),
    "sceKernelStopModule": ((0, "module"),),
    "sceKernelUnloadModule": ((0, "module"),),
    "sceKernelQueryModuleInfo": ((0, "module"),),
    "sceIoClose": ((0, "file"),),
    "sceIoDclose": ((0, "file"),),
    "sceIoDread": ((0, "file"),),
    "sceIoIoctl": ((0, "file"),),
    "sceIoLseek": ((0, "file"),),
    "sceIoRead": ((0, "file"),),
    "sceIoWrite": ((0, "file"),),
}


def creator_kind(name):
    if not name:
        return None
    if name in UID_CREATE:
        return UID_CREATE[name]
    prefix = "sceKernelCreate"
    if name.startswith(prefix):
        return name[len(prefix):].lower()
    return None


def map_uids(calls, per_thread=False):
    maps = {}
    local = {}

    def bind(kind, raw, owner="kernel"):
        if not isinstance(raw, int) or raw < 0 or raw >= 0x80000000:
            return raw
        m = maps.setdefault(kind, {})
        if raw not in m:
            if per_thread:
                key = (kind, owner)
                idx = local.get(key, 0)
                local[key] = idx + 1
                m[raw] = "%s:%s:%d" % (kind, owner, idx)
            else:
                m[raw] = "%s:%d" % (kind, len(m))
        return m[raw]

    def lookup(kind, raw, allow_zero=False, owner="kernel"):
        if not isinstance(raw, int) or raw >= 0x80000000:
            return raw
        if raw <= 0 and not allow_zero:
            return raw
        m = maps.get(kind)
        if m and raw in m:
            return m[raw]
        if per_thread:
            # Kernel-owned object whose creation is outside the trace.
            return bind(kind, raw, "kernel")
        return raw

    for c in calls:
        owner = c.get("_tkey") or "kernel"
        tid = c.get("thread")
        if isinstance(tid, int) and tid >= 0:
            bind("thread", tid, owner)
        args = list(c.get("args") or [])
        mapped_args = list(args)
        for idx, kind in UID_ARGS.get(c.get("name"), ()):
            if 0 <= idx < len(mapped_args):
                mapped_args[idx] = lookup(kind, mapped_args[idx], owner=owner)
        c["_uid_args"] = mapped_args
        ret = c.get("ret")
        name = c.get("name")
        kind = creator_kind(name)
        if isinstance(ret, int):
            if kind and 0 < ret < 0x80000000:
                c["_uid_ret"] = bind(kind, ret, owner)
            elif name in UID_RETURN:
                rkind = UID_RETURN[name]
                if per_thread:
                    m = maps.get(rkind)
                    if m and ret in m:
                        c["_uid_ret"] = m[ret]
                    else:
                        c["_uid_ret"] = bind(rkind, ret, "kernel")
                else:
                    c["_uid_ret"] = bind(rkind, ret)
            else:
                c["_uid_ret"] = ret
        else:
            c["_uid_ret"] = ret


def annotate_threads(calls, mode):
    if mode == "per_thread":
        has_names = any(c.get("thread_name") for c in calls)
        if not has_names:
            annotate_threads(calls, "ordinal")
            return
        for c in calls:
            name = c.get("thread_name")
            c["_tkey"] = name if name and name not in ("root", "module_start") else "root"
        return
    if mode == "ordinal":
        mapping = {}
        for c in calls:
            tid = c.get("thread")
            if tid not in mapping:
                mapping[tid] = "T%d" % len(mapping)
            c["_tkey"] = mapping[tid]
    elif mode == "name_or_id":
        for c in calls:
            tname = c.get("thread_name")
            c["_tkey"] = tname if tname else "id:%s" % (c.get("thread"),)
    else:
        for c in calls:
            c["_tkey"] = "id:%s" % (c.get("thread"),)


def filter_calls(calls, cfg):
    ignore = set(cfg.get("ignore_calls", []))
    kept = []
    dropped = 0
    for c in calls:
        if c.get("name") in ignore:
            dropped += 1
        else:
            kept.append(c)
    return kept, dropped


def fmt_call(c):
    args = " ".join("?" if a is None else "0x%08x" % a for a in (c.get("args") or []))
    strs = c.get("strs") or {}
    st = " ".join("%s=%r" % (k, v) for k, v in strs.items())
    ret = c.get("ret")
    rs = "null" if ret is None else "0x%08x" % ret
    th = c.get("thread_name") or ("0x%x" % c.get("thread", -1))
    return "#%s [%s] %s:%s(%s) args=[%s] strs={%s} ret=%s t_us=%s" % (
        c.get("seq"), th, c.get("lib"), c.get("name"), c.get("nid"), args, st, rs, c.get("t_us"))


def compare_calls(ref, got, cfg):
    """Return None if the masked call sequences match, else a divergence dict."""
    rk = [call_key(c, cfg) for c in ref]
    gk = [call_key(c, cfg) for c in got]
    n = min(len(rk), len(gk))
    for i in range(n):
        if rk[i] != gk[i]:
            return {"index": i, "ref": ref[i], "got": got[i],
                    "kind": "mismatch", "ref_rest": ref[i:], "got_rest": got[i:]}
    if len(rk) != len(gk):
        return {"index": n, "ref": ref[n] if n < len(ref) else None,
                "got": got[n] if n < len(got) else None,
                "kind": "ref_longer" if len(rk) > len(gk) else "got_longer",
                "ref_rest": ref[n:], "got_rest": got[n:]}
    return None


def _ret_ignored(c, cfg):
    return c.get("name") in set(cfg.get("ret_ignore", []))


def compare_per_thread(ref, got, cfg):
    """Compare each thread's own call sequence, then cross-thread sync order."""
    rthreads = {}
    gthreads = {}
    for c in ref:
        rthreads.setdefault(c.get("_tkey", "root"), []).append(c)
    for c in got:
        gthreads.setdefault(c.get("_tkey", "root"), []).append(c)
    for label in sorted(set(rthreads) | set(gthreads)):
        a = rthreads.get(label, [])
        b = gthreads.get(label, [])
        n = min(len(a), len(b))
        for i in range(n):
            if call_key(a[i], cfg) != call_key(b[i], cfg):
                return {"kind": "thread_call", "thread": label, "index": i,
                        "ref": a[i], "got": b[i], "ref_len": len(a), "got_len": len(b),
                        "ref_thread": a, "got_thread": b}
            if not _ret_ignored(a[i], cfg):
                ra = a[i].get("_uid_ret", a[i].get("ret"))
                rb = b[i].get("_uid_ret", b[i].get("ret"))
                if ra is not None and rb is not None and ra != rb:
                    return {"kind": "thread_return", "thread": label, "index": i,
                            "ref": a[i], "got": b[i], "ref_ret": ra, "got_ret": rb,
                            "ref_len": len(a), "got_len": len(b),
                            "ref_thread": a, "got_thread": b}
        if len(a) != len(b):
            return {"kind": "thread_length", "thread": label, "index": n,
                    "ref": a[n] if n < len(a) else None,
                    "got": b[n] if n < len(b) else None,
                    "ref_len": len(a), "got_len": len(b),
                    "ref_thread": a, "got_thread": b}
    rsync = [c for c in ref if is_sync_call(c.get("name"))]
    gsync = [c for c in got if is_sync_call(c.get("name"))]
    n = min(len(rsync), len(gsync))
    for i in range(n):
        rk = (rsync[i].get("_tkey", "root"), call_key(rsync[i], cfg))
        gk = (gsync[i].get("_tkey", "root"), call_key(gsync[i], cfg))
        if rk != gk:
            return {"kind": "sync_order", "index": i, "ref": rsync[i], "got": gsync[i],
                    "ref_sync": rsync, "got_sync": gsync}
    if len(rsync) != len(gsync):
        return {"kind": "sync_length", "index": n,
                "ref": rsync[n] if n < len(rsync) else None,
                "got": gsync[n] if n < len(gsync) else None,
                "ref_sync": rsync, "got_sync": gsync}
    return None


def report_per_thread_div(div, cfg, ctx):
    kind = div["kind"]
    if kind in ("thread_call", "thread_return", "thread_length"):
        label = div["thread"]
        idx = div["index"]
        print("per-thread divergence in thread %s at thread call index %d (%s)" %
              (label, idx, kind))
        a = div["ref_thread"]
        b = div["got_thread"]
        lo = max(0, idx - ctx)
        for j in range(lo, idx):
            print("  = " + fmt_call(a[j]))
        if div["ref"] is not None:
            print("  - " + fmt_call(div["ref"]))
        else:
            print("  - <thread call sequence ended>")
        if div["got"] is not None:
            print("  + " + fmt_call(div["got"]))
        else:
            print("  + <thread call sequence ended>")
        if kind == "thread_return":
            print("  return v0 ref=%s got=%s" % (div["ref_ret"], div["got_ret"]))
        for j in range(idx + 1, min(len(a), idx + 1 + ctx)):
            print("  ~ ref " + fmt_call(a[j]))
        print("  thread lengths: ref %d, got %d" % (div["ref_len"], div["got_len"]))
        return
    print("cross-thread sync divergence at sync index %d (%s)" % (div["index"], kind))
    rs = div["ref_sync"]
    gs = div["got_sync"]
    idx = div["index"]
    for j in range(max(0, idx - ctx), idx):
        print("  = " + fmt_call(rs[j]))
    print("  - " + (fmt_call(div["ref"]) if div["ref"] else "<sync list ended>"))
    print("  + " + (fmt_call(div["got"]) if div["got"] else "<sync list ended>"))
    for j in range(idx + 1, min(len(rs), idx + 1 + ctx)):
        print("  ~ ref " + fmt_call(rs[j]))
    print("  sync lengths: ref %d, got %d" % (len(rs), len(gs)))


def compare_states(ref, got, cfg, ignore_hashes=False):
    if ignore_hashes:
        return None
    keys = cfg.get("state_hashes") or ["ram_hash", "data_hash"]
    ignored_states = set(cfg.get("ignore_states", []))
    ignore_map = cfg.get("ignore_hashes", {})
    for name, rstate in ref.items():
        if name in ignored_states or name not in got:
            continue
        gstate = got[name]
        skip = set(ignore_map.get(name, [])) | set(ignore_map.get("*", []))
        for h in keys:
            if h in skip:
                continue
            rv = rstate.get("hashes", {}).get(h)
            gv = gstate.get("hashes", {}).get(h)
            if rv is None and gv is None:
                continue
            if rv != gv:
                return {"state": name, "hash": h, "ref": rv, "got": gv}
    return None


def compare_returns(ref, got, prefix, cfg):
    skip = set(cfg.get("ret_ignore", []))
    for i in range(prefix):
        r = ref[i]
        g = got[i]
        if r.get("name") in skip:
            continue
        rv = r.get("_uid_ret", r.get("ret"))
        gv = g.get("_uid_ret", g.get("ret"))
        if rv is None or gv is None:
            continue
        if rv != gv:
            return {"index": i, "ref": r, "got": g, "ref_v0": rv, "got_v0": gv}
    return None


def report_return_div(div, ref, got, ctx):
    idx = div["index"]
    print("return-value divergence at call index %d" % idx)
    lo = max(0, idx - ctx)
    for j in range(lo, idx):
        print("  = #%s %s v0 ref=%s got=%s" % (
            ref[j].get("seq"), ref[j].get("name"),
            ref[j].get("_uid_ret", ref[j].get("ret")),
            got[j].get("_uid_ret", got[j].get("ret"))))
    print("  - #%s %s v0 ref=%s got=%s" % (
        div["ref"].get("seq"), div["ref"].get("name"),
        div["ref_v0"], div["got_v0"]))


def load_config(path):
    path = path or DEFAULT_CONFIG
    cfg = {"ignore_calls": [], "arg_masks": {}, "argc": {},
           "state_hashes": ["ram_hash", "data_hash"],
           "ignore_states": [], "ignore_hashes": {}, "context": 3,
           "thread_mode": "ordinal"}
    argc_file = ROOT / "tools" / "trace" / "argc.json"
    if path and Path(path).exists():
        data = json.loads(Path(path).read_text())
        cfg.update(data)
        if data.get("argc_file"):
            argc_file = Path(data["argc_file"])
    if argc_file.exists():
        base = json.loads(argc_file.read_text())
        base.update(cfg.get("argc") or {})
        cfg["argc"] = base
    return cfg


def report_call_div(div, ref, got, ctx):
    idx = div["index"]
    print("first divergence at call index %d (%s)" % (idx, div["kind"]))
    lo = max(0, idx - ctx)
    for j in range(lo, idx):
        print("  = " + fmt_call(ref[j]))
    if div["ref"] is not None:
        print("  - " + fmt_call(div["ref"]))
    else:
        print("  - <trace ended>")
    if div["got"] is not None:
        print("  + " + fmt_call(div["got"]))
    else:
        print("  + <trace ended>")
    hi = min(len(ref), idx + 1 + ctx)
    for j in range(idx + 1, hi):
        print("  ~ ref " + fmt_call(ref[j]))
    return


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("ref")
    ap.add_argument("got")
    ap.add_argument("--config", default=str(DEFAULT_CONFIG) if DEFAULT_CONFIG.exists() else None)
    ap.add_argument("--ignore-hashes", action="store_true")
    ap.add_argument("--context", type=int, default=None)
    ap.add_argument("--mode", choices=("per-thread", "strict"), default="per-thread",
                    help="per-thread (M1 gate) or strict global call order")
    ap.add_argument("--strict", action="store_true", help="alias for --mode strict")
    args = ap.parse_args()
    cfg = load_config(args.config)
    ctx = args.context if args.context is not None else int(cfg.get("context", 3))
    try:
        rh, rcalls, rstates = load_trace(args.ref)
        gh, gcalls, gstates = load_trace(args.got)
    except (OSError, ValueError) as exc:
        print("error: %s" % exc, file=sys.stderr)
        return 2
    compare_mode = "strict" if args.strict else args.mode
    if compare_mode == "per-thread":
        annotate_threads(rcalls, "per_thread")
        annotate_threads(gcalls, "per_thread")
        ref, rmasked = filter_calls(rcalls, cfg)
        got, gmasked = filter_calls(gcalls, cfg)
        map_uids(ref, per_thread=True)
        map_uids(got, per_thread=True)
        div = compare_per_thread(ref, got, cfg)
        if div is not None:
            report_per_thread_div(div, cfg, ctx)
            print("masked: ref %d, got %d" % (rmasked, gmasked))
            return 1
        sdiv = compare_states(rstates, gstates, cfg, args.ignore_hashes)
        if sdiv is not None:
            print("state divergence at %s: %s ref=%s got=%s" % (
                sdiv["state"], sdiv["hash"], sdiv["ref"], sdiv["got"]))
            return 1
        nstates = 0 if args.ignore_hashes else len(rstates.keys() & gstates.keys())
        nsync = len([c for c in ref if is_sync_call(c.get("name"))])
        print("MATCH (per-thread): %d calls (%d ref masked, %d got masked), threads=%d, sync=%d, states=%d" % (
            len(ref), rmasked, gmasked,
            len({c.get("_tkey") for c in ref} | {c.get("_tkey") for c in got}), nsync, nstates))
        return 0
    mode = cfg.get("thread_mode", "ordinal")
    annotate_threads(rcalls, mode)
    annotate_threads(gcalls, mode)
    ref, rmasked = filter_calls(rcalls, cfg)
    got, gmasked = filter_calls(gcalls, cfg)
    map_uids(ref)
    map_uids(got)
    div = compare_calls(ref, got, cfg)
    prefix = div["index"] if div is not None else min(len(ref), len(got))
    rdiv = compare_returns(ref, got, prefix, cfg)
    if rdiv is not None:
        report_return_div(rdiv, ref, got, ctx)
        if div is not None:
            print("call divergence follows at index %d" % div["index"])
        return 1
    if div is not None:
        report_call_div(div, ref, got, ctx)
        print("masked: ref %d, got %d" % (rmasked, gmasked))
        return 1
    sdiv = compare_states(rstates, gstates, cfg, args.ignore_hashes)
    if sdiv is not None:
        print("state divergence at %s: %s ref=%s got=%s" % (
            sdiv["state"], sdiv["hash"], sdiv["ref"], sdiv["got"]))
        return 1
    nstates = 0 if args.ignore_hashes else len(rstates.keys() & gstates.keys())
    print("MATCH: %d calls (%d ref masked, %d got masked), states=%d" % (
        len(ref), rmasked, gmasked, nstates))
    return 0


if __name__ == "__main__":
    sys.exit(main())
