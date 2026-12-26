"""Land staged, compile-clean files into rewrite/<folder>, honouring skip manifests."""
import glob
import json
import os
import shutil

from . import inputs as inp


def _load_skip(paths):
    skip = set()
    files = set()
    for p in paths:
        if not p or not os.path.exists(p):
            continue
        try:
            d = json.load(open(p))
        except Exception:
            continue
        groups = d if isinstance(d, list) else []
        if isinstance(d, dict):
            for key in ('hand_maintained', 'failing_moved', 'skip', 'skipped', 'hand_edited'):
                groups.extend(d.get(key, []) or [])
        for e in groups:
            if isinstance(e, str):
                files.add(e)
                a = e
            elif isinstance(e, dict):
                a = e.get('addr')
                if e.get('path'):
                    files.add(e['path'])
            else:
                continue
            try:
                skip.add(int(str(a), 16))
            except Exception:
                pass
    return skip, files


def land(folder, stage_root=None, rewrite_root=None, skip_manifest=None,
         replace_existing=False, replace_header=False):
    stage_root = stage_root or os.path.join(inp.ROOT, 'work', 'gen', 'out')
    rewrite_root = rewrite_root or os.path.join(inp.ROOT, 'rewrite')
    outdir = os.path.join(stage_root, folder)
    mpath = os.path.join(stage_root, folder + '.manifest.json')
    if not os.path.exists(mpath):
        raise RuntimeError('no manifest for ' + folder + ' (run generate and check first)')
    m = json.load(open(mpath))
    manifests = [skip_manifest] if skip_manifest else []
    manifests.append(os.path.join(inp.ROOT, 'work', 'gen', 'skip_manifest.json'))
    # Also honour an owning range's manifest when the folder carries its prefix.
    for base in ('r2', 'r4u', 'r6', 'r7u', 'r8u', 'c2r3'):
        if folder.startswith(base):
            manifests.append(os.path.join(inp.ROOT, 'work', base, 'skip_manifest.json'))
    skip_addrs, skip_files = _load_skip(manifests)
    target = os.path.join(rewrite_root, folder)
    hdr = os.path.join(outdir, folder + '.h')
    target_hdr = os.path.join(target, folder + '.h')
    landed = []
    skipped = []
    eligible = []
    for row in m.get('functions', []):
        if row.get('status') != 'generated':
            continue
        name = row.get('name')
        addr = int(row['addr'], 16)
        if addr in skip_addrs:
            skipped.append({'addr': row['addr'], 'reason': 'skip manifest'})
            continue
        if row.get('compile_clean') is not True:
            skipped.append({'addr': row['addr'], 'reason': 'not compile-clean'})
            continue
        src = os.path.join(outdir, name + '.c')
        if not os.path.exists(src):
            skipped.append({'addr': row['addr'], 'reason': 'staged file missing'})
            continue
        dst = os.path.join(target, name + '.c')
        if os.path.exists(dst) and not replace_existing:
            skipped.append({'addr': row['addr'], 'reason': 'target exists; --replace-existing to overwrite'})
            continue
        eligible.append((row, src, dst))
    if not eligible:
        json.dump(m, open(mpath, 'w'), indent=1)
        return {'folder': folder, 'landed': landed, 'skipped': skipped}
    os.makedirs(target, exist_ok=True)
    if os.path.exists(hdr):
        if not os.path.exists(target_hdr) or replace_header:
            shutil.copy2(hdr, target_hdr)
        else:
            skipped.append({'header': folder + '.h', 'reason': 'existing header; --replace-header to overwrite'})
    for row, src, dst in eligible:
        shutil.copy2(src, dst)
        row['landed'] = True
        row['landed_path'] = os.path.relpath(dst, inp.ROOT)
        landed.append(row['landed_path'])
    json.dump(m, open(mpath, 'w'), indent=1)
    return {'folder': folder, 'landed': landed, 'skipped': skipped}
