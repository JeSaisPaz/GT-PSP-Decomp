"""Does a new texture still show the original? Both at the original's size, softened over 3x3 of its pixels."""
from typing import NamedTuple

import numpy as np

MEAN, P99 = 4.0, 16.0  # of 255; docs/specs/2026-12-31-hd-tracks-design.md, set by what the owner approves


class Result(NamedTuple):
    mean: float
    p99: float
    ok: bool


def shrink(a, h, w):
    """Averages whole blocks; colour counts by its alpha."""
    a = np.asarray(a, np.float32)
    y, x = a.shape[0] // h, a.shape[1] // w
    alpha = np.maximum(a[..., 3:], 1e-3)
    blocks = np.concatenate([a[..., :3] * alpha, alpha], 2).reshape(h, y, w, x, 4).mean((1, 3))
    return np.concatenate([blocks[..., :3] / blocks[..., 3:], np.where(blocks[..., 3:] < 2e-3, 0, blocks[..., 3:])], 2)


def soften(a):
    p = np.pad(a, ((1, 1), (1, 1), (0, 0)), 'edge')
    return sum(p[y:y + a.shape[0], x:x + a.shape[1]] for y in range(3) for x in range(3)) / 9


def seen(a, full=None):
    """What shows: colour as far as it covers, and the cover."""
    a = np.asarray(a, np.float32)
    cover = a[..., 3:] / (full or max(float(a[..., 3].max()), 1))
    return np.concatenate([a[..., :3] * cover, cover * 255], 2)


def edges(original, step=40):
    """Pixels on or beside a hard edge of the original: a drawing may differ there."""
    s = seen(original)
    p = np.pad(s, ((1, 1), (1, 1), (0, 0)), 'edge')
    near = np.stack([p[y:y + s.shape[0], x:x + s.shape[1]] for y in range(3) for x in range(3)])
    hard = ((near.max(0) - near.min(0)).max(2) > step)
    q = np.pad(hard, 1)
    return np.any([q[y:y + s.shape[0], x:x + s.shape[1]] for y in range(3) for x in range(3)], 0)


def compare(original, new, edges=None, full=None):
    h, w = original.shape[:2]
    off = np.abs(soften(seen(original, full)) - soften(seen(shrink(new, h, w), full)))
    if edges is not None and not edges.all():
        off = off[~edges]
    off = off.reshape(-1, 4)
    mean, p99 = float(off.mean(0).max()), float(np.percentile(off.max(1), 99))
    return Result(round(mean, 2), round(p99, 2), mean <= MEAN and p99 <= P99)


def compare_model(original, new, people=False, cover=0.6):
    """Our own model has its own outline: the colour is compared where both cover, and most of the original has to be
    covered and little beside it. The owner asked for depth and leaves instead of the original's edge (gate A). People are
    dressed and placed after the original, not on it: only their place is checked."""
    h, w = original.shape[:2]
    small = shrink(new, h, w)
    was, now = original[..., 3] > original[..., 3].max() / 3, small[..., 3] > new[..., 3].max() / 3
    both = (was & now)[..., None].astype(np.float32)
    off = np.abs(soften((original[..., :3].astype(np.float32) - small[..., :3]) * both) / np.maximum(soften(both), 0.1))[both[..., 0] > 0]
    mean, same = float(off.mean(0).max()), float((was & now).sum() / (was | now).sum())
    return Result(round(mean, 2), round(100 * same), (people or mean <= 3 * MEAN) and same >= (0.4 if people else cover))
