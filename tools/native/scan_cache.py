"""Results of per-object scans, kept in the link directory until an object of the folder changes."""
import hashlib
import os
import pickle
import sys
from collections import defaultdict
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path


def _stamp(path):
    st = os.stat(path)
    return path, st.st_mtime_ns, st.st_size


def _run(fn, folder, items, cache):
    """fn(items) or its stored result. items: [(object path, further input), ...] of one folder."""
    source = Path(sys.modules[fn.__module__].__file__).read_bytes()
    key = hashlib.sha256(source + repr([(_stamp(obj), extra) for obj, extra in items]).encode()).digest()
    entry = cache / f"{fn.__name__}-{folder}.pickle"
    try:
        with open(entry, "rb") as f:
            if f.read(len(key)) == key:
                return pickle.load(f)
    except (OSError, EOFError, pickle.UnpicklingError):
        pass
    result = fn(items)
    entry.parent.mkdir(parents=True, exist_ok=True)
    tmp = entry.with_suffix(f".{os.getpid()}")
    tmp.write_bytes(key + pickle.dumps(result, pickle.HIGHEST_PROTOCOL))
    tmp.replace(entry)
    return result


def by_folder(fn, items, cache, jobs):
    """fn over the items of each object folder, in worker processes and in folder order."""
    folders = defaultdict(list)
    for item in items:
        folders[Path(item[0]).parent.name].append(item)
    with ProcessPoolExecutor(max_workers=jobs) as ex:
        futures = [ex.submit(_run, fn, folder, part, Path(cache)) for folder, part in folders.items()]
        for future in futures:
            yield future.result()
