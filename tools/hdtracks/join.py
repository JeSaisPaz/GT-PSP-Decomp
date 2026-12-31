"""The trial joiner: a texture of the game and our materials or drawings become one of many times the size.

Everything finer than a pixel of the original comes from us, everything coarser from the original. No network, no guess:
the same input gives the same picture. rust/hdtracks takes over from this file; until then the recipes are tried here.
"""
import subprocess
import tempfile
from dataclasses import dataclass, field
from pathlib import Path

import numpy as np
from PIL import Image

from measure import edges, shrink, soften

MAX_SIDE = 2048


@dataclass
class Recipe:
    key: str
    kind: str
    times: int
    source: str = '-'
    options: dict = field(default_factory=dict)

    @classmethod
    def read(cls, line):
        key, kind, times, source, options = (line.rstrip('\n').split('\t') + [''])[:5]
        return cls(key, kind, int(times), source, dict(o.split('=', 1) for o in options.split(',') if o))

    def number(self, name, other):
        return float(self.options.get(name, other))


# ---- pictures as float32, height x width x channels ---------------------------------------------------------------

def modes(wrap):
    return ('wrap' if 'y' in wrap else 'edge', 'wrap' if 'x' in wrap else 'edge')


def padded(a, n, wrap):
    y, x = modes(wrap)
    return np.pad(np.pad(a, ((n, n), (0, 0), (0, 0)), y), ((0, 0), (n, n), (0, 0)), x)


def blur(a, sigma, wrap):
    """Gaussian, each axis by its transform."""
    a = np.asarray(a, np.float32)
    n = int(np.ceil(3.5 * sigma)) + 1
    for axis, mode in enumerate(modes(wrap)):
        pad = [(0, 0)] * a.ndim
        pad[axis] = (n, n)
        p = np.pad(a, pad, mode)
        size = p.shape[axis]
        f = np.exp(-2 * (np.pi * sigma * np.fft.rfftfreq(size)) ** 2).astype(np.float32)
        p = np.fft.irfft(np.fft.rfft(p, axis=axis) * f.reshape([-1 if i == axis else 1 for i in range(a.ndim)]), size, axis)
        a = np.take(p, np.arange(n, size - n), axis).astype(np.float32)
    return a


def resize(a, h, w, how=Image.BICUBIC):
    return np.dstack([np.asarray(Image.fromarray(a[..., c]).resize((w, h), how)) for c in range(a.shape[2])])


def enlarge(a, times, wrap):
    n = 4
    p = padded(np.asarray(a, np.float32), n, wrap)
    big = resize(p, p.shape[0] * times, p.shape[1] * times)
    return big[n * times:-n * times, n * times:-n * times]


def without_dither(a, wrap, step=16.0):
    """Each pixel with its neighbours of nearly the same colour: takes the checkers of a 16-colour palette, leaves edges."""
    for _ in range(3):
        p = padded(a, 1, wrap)
        total, weight = np.zeros_like(a), np.zeros(a.shape[:2] + (1,), np.float32)
        for y in range(3):
            for x in range(3):
                near = p[y:y + a.shape[0], x:x + a.shape[1]]
                w = np.exp(-((near - a) ** 2).sum(2, keepdims=True) / (6 * step ** 2)) * (1.0, 1.0, 0.5)[abs(y - 1) + abs(x - 1)]
                total += near * w
                weight += w
        a = total / weight
    return a


def filled(a, wrap):
    """The colours of what covers, carried on into what is clear."""
    cover = a[..., 3:] / max(float(a[..., 3].max()), 1)
    colour, weight = a[..., :3] * cover, cover
    out, have = a[..., :3].copy(), cover[..., 0] > 0.5
    for sigma in (1, 2, 4, 8, 16):
        c, w = blur(colour, sigma, wrap), blur(weight, sigma, wrap)
        take = ~have & (w[..., 0] > 0.05)
        out[take] = (c / np.maximum(w, 1e-4))[take]
        have |= take
    return out


# ---- materials -----------------------------------------------------------------------------------------------------

def laid(material, density, h, w, rng, wrap):
    """h x w of the material, `density` of its pixels for one of ours, repeating where the texture does."""
    side = max(int(round(material.shape[0] / density)), 8)
    m = np.asarray(material, np.float32)
    if side != material.shape[0]:
        m = resize(m, side, side, Image.LANCZOS if density > 1 else Image.BICUBIC)
    y, x = rng.integers(0, side, 2)
    fy, fx = (h // 4 if 'y' in wrap else 0), (w // 4 if 'x' in wrap else 0)
    m = m[np.ix_((y + np.arange(h + fy)) % side, (x + np.arange(w + fx)) % side)]
    middle = m.mean((0, 1))
    for axis, (n, f) in enumerate(((h, fy), (w, fx))):
        if f:
            t = np.linspace(0, 1, f, endpoint=False, dtype=np.float32).reshape((-1, 1, 1) if axis == 0 else (1, -1, 1))
            m = np.moveaxis(m, axis, 0)
            t = np.moveaxis(t, axis, 0)
            head = middle + (t * (m[:f] - middle) + (1 - t) * (m[n:n + f] - middle)) / np.sqrt(t ** 2 + (1 - t) ** 2)
            m = np.moveaxis(np.concatenate([head, m[f:n]]), 0, axis)
    return m


def luminance(a):
    return a[..., :3] @ np.array([0.3, 0.6, 0.1], np.float32)


def contrast(original, times, wrap):
    """How lively the original is, place by place: what is finer goes on with the same strength."""
    fine = luminance(original - blur(original, 1.2, wrap))[..., None]
    return enlarge(np.sqrt(blur(fine ** 2, 2.0, wrap).clip(0)), times, wrap).clip(0)


def detail(original, material, times, wrap, gain, density, rng, least=1.0):
    """What the material has up to about the size of a pixel of the original, as lively as the original is there."""
    h, w = original.shape[0] * times, original.shape[1] * times
    m = laid(material[..., :3], density, h, w, rng, wrap)
    fine = m - blur(m, times * 1.1, wrap)
    grey = luminance(fine)[..., None]
    fine = grey + (fine - grey) * 0.5  # its colours are not the original's
    fine /= max(float(grey.std()), 1e-3)
    fine = 3 * np.tanh(fine / 3)  # single glints and holes do not jump out
    return fine * np.maximum(contrast(original, times, wrap) * gain, least)


def cheapest(cost):
    """The way from top to bottom over the least cost: for each row the column where the new piece begins."""
    total = cost.copy()
    for y in range(1, len(cost)):
        p = np.pad(total[y - 1], 1, constant_values=np.inf)
        total[y] += np.minimum(np.minimum(p[:-2], p[1:-1]), p[2:])
    x = int(total[-1].argmin())
    way = [x]
    for y in range(len(cost) - 2, -1, -1):
        low = max(x - 1, 0)
        x = low + int(total[y, low:x + 2].argmin())
        way.append(x)
    return np.array(way[::-1])


def pieces(original, material, times, wrap, gain, density, rng):
    """Pieces of the material, each the one whose shrunk form is nearest to the original at its place."""
    h, w = original.shape[:2]
    side = max(int(round(material.shape[0] / density)) // times, 24)
    big = np.asarray(resize(np.asarray(material[..., :3], np.float32), side * times, side * times, Image.LANCZOS))
    big -= blur(big, times * 4, 'xy')
    grey = luminance(big)[..., None]
    big = grey + (big - grey) * 0.4
    small = big.reshape(side, times, side, times, 3).mean((1, 3))
    big /= max(float(luminance(small).std()), 1e-3)
    small = luminance(small) / max(float(luminance(small).std()), 1e-3)
    wanted = luminance(original - blur(original, 4, wrap))
    strength = max(float(wanted.std()), 1.0)
    wanted = wanted / strength

    step, over = 3, 2  # pixels of the original: a piece covers `step`, and `over` of the one before it
    size = step + over
    here = np.pad(np.pad(wanted, ((0, size), (0, 0)), modes(wrap)[0]), ((0, 0), (0, size)), modes(wrap)[1])
    at = np.stack(np.meshgrid(np.arange(side - size), np.arange(side - size), indexing='ij'), -1).reshape(-1, 2)
    if len(at) > 12000:
        at = at[rng.choice(len(at), 12000, replace=False)]
    windows = np.lib.stride_tricks.sliding_window_view(small, (size, size))
    have = windows[at[:, 0], at[:, 1]].reshape(len(at), -1)
    have_sum = (have ** 2).sum(1)
    out = np.zeros(((h + size) * times, (w + size) * times, 3), np.float32)
    s, o = size * times, over * times
    for y in range(0, h, step):
        for x in range(0, w, step):
            target = here[y:y + size, x:x + size].ravel()
            far = have_sum - 2 * have @ target
            best = at[rng.choice(np.argpartition(far, 4)[:4])] * times
            new = big[best[0]:best[0] + s, best[1]:best[1] + s]
            old = out[y * times:y * times + s, x * times:x * times + s]
            take = np.ones((s, s), np.float32)
            ramp = np.arange(s)
            if x:
                cut = cheapest(((new - old)[:, :o] ** 2).sum(2))
                take = np.minimum(take, np.clip((ramp[None] - cut[:, None]) / 3 + 0.5, 0, 1))
            if y:
                cut = cheapest(((new - old)[:o] ** 2).sum(2).T)
                take = np.minimum(take, np.clip((ramp[:, None] - cut[None]) / 3 + 0.5, 0, 1))
            old += (new - old) * take[..., None]
    out = out[:h * times, :w * times]
    for axis, name in enumerate('yx'):  # the last pieces run into the first
        if name in wrap:
            n = 2 * times
            t = np.linspace(0, 1, n, endpoint=False, dtype=np.float32).reshape((-1, 1, 1) if axis == 0 else (1, -1, 1))
            a = np.moveaxis(out, axis, 0)
            t = np.moveaxis(t, axis, 0)
            a[:n] = (t * a[:n] + (1 - t) * a[-n:][::-1]) / np.sqrt(t ** 2 + (1 - t) ** 2)
    return out * strength * gain


# ---- the kinds -----------------------------------------------------------------------------------------------------

def pulled_back(original, new, wrap, weight=None, own=0.0):
    """Colour and light of the original, as measure.compare() sees them. `own`: how much of its single pixels comes back
    too, so that from afar, where only they are seen, it is as lively as before; 0 where they are dither."""
    h, w = original.shape[:2]
    times = new.shape[0] // h
    w3 = np.ones((h, w, 1), np.float32) if weight is None else weight[..., None]
    for _ in range(3):
        off = soften((original[..., :3] - shrink(new, h, w)[..., :3]) * w3) / np.maximum(soften(w3), 0.12)
        new[..., :3] += enlarge(off, times, wrap)
        new[..., :3] = new[..., :3].clip(0, 255)
    if own:
        off = (original[..., :3] - shrink(new, h, w)[..., :3]) * np.clip(w3 - 0.02, 0, 1)
        new[..., :3] = (new[..., :3] + own * enlarge(off, times, wrap)).clip(0, 255)
    return new


def with_alpha(original, colour, times, wrap):
    alpha = original[..., 3:]
    if alpha.min() == alpha.max():
        big = np.full(colour.shape[:2] + (1,), alpha.flat[0], np.float32)
    else:
        big = enlarge(alpha, times, wrap).clip(alpha.min(), alpha.max())
    return np.concatenate([colour, big], 2)


def smooth(original, times, wrap, grain, rng):
    clean = without_dither(original[..., :3], wrap)
    new = enlarge(clean, times, wrap)
    if grain:
        new += blur(rng.normal(0, 1, new.shape[:2] + (1,)).astype(np.float32), 0.7, wrap) * 2.5 * grain
    return pulled_back(np.concatenate([clean, original[..., 3:]], 2), with_alpha(original, new, times, wrap), wrap)


def surface(original, material, times, wrap, gain, density, rng, way, least, dither, own):
    clean = without_dither(original[..., :3], wrap, dither)
    if way == 'pieces':
        new = enlarge(blur(clean, 1.4, wrap), times, wrap) + pieces(original[..., :3], material, times, wrap, gain, density, rng)
        gain, least = 0.3 * gain, 0.3 * least
    else:
        new = enlarge(blur(clean, 0.5, wrap), times, wrap)
    new = new + detail(original[..., :3], material, times, wrap, gain, density, rng, least)
    return pulled_back(np.concatenate([clean, original[..., 3:]], 2), with_alpha(original, new, times, wrap), wrap, own=own)


def bands(original, parts, times, wrap, rng, make):
    """Several materials side by side, as a verge has them: `parts` is ((name, where it ends), ...) from the left."""
    out, left = None, 0
    ragged = blur(rng.normal(0, 1, (original.shape[0] * times, original.shape[1] * times, 1)).astype(np.float32), times * 0.35, wrap)
    ragged += 2 * blur(rng.normal(0, 1, ragged.shape).astype(np.float32), times * 1.2, wrap) * (1.2 / 0.35)
    ragged = ragged[..., 0] / max(float(ragged.std()), 1e-6)
    across = (np.arange(original.shape[1] * times) + 0.5) / times
    for name, end in parts:
        one = make(name)
        if out is None:
            out = one
        else:
            take = np.clip((across[None] - left + 0.8 * ragged) * times * 0.3 + 0.5, 0, 1)[..., None]
            out = out + (one - out) * take
        left = end
    return out


def cutout(original, material, times, wrap, gain, density, rng, least, dither, own, way, rough):
    full = max(float(original[..., 3].max()), 1)
    cover = original[..., 3:] / full
    colour = filled(original, wrap)
    clean = without_dither(colour, wrap, dither)
    state = rng.bit_generator.state
    if way == 'pieces':  # leaves in clumps, light and dark where the original has them
        new = enlarge(blur(clean, 0.9, wrap), times, wrap) + pieces(colour, material, times, wrap, gain, density, rng)
        new += detail(colour, material, times, wrap, 0.3 * gain, density, rng, 0.3 * least)
    else:
        new = enlarge(blur(clean, 0.4, wrap), times, wrap) + detail(colour, material, times, wrap, gain, density, rng, least)
    # Where the outline runs inside a pixel is ours: leaf by leaf, as the material's own holes have it.
    rng.bit_generator.state = state
    h, w = new.shape[:2]
    leaf = laid(material, density, h, w, rng, wrap)
    leaf = luminance(leaf)[..., None] * (leaf[..., 3:] / 255)
    holes = blur(leaf, times * 0.06, wrap) - blur(leaf, times * 1.2, wrap)  # lit leaves stand out, the dark between them goes
    order = np.argsort(np.argsort(holes.ravel(), kind='stable'), kind='stable').reshape(h, w, 1) / (h * w)
    field_ = enlarge(cover, times, wrap)
    for _ in range(4):
        near = np.clip(1.25 - np.abs(field_ - 0.5) * 2, 0, 1)
        alpha = np.clip((field_ - 0.5 + (order - 0.5) * rough * near) * times * 0.5 + 0.5, 0, 1)
        off = soften(cover - alpha.reshape(original.shape[0], times, original.shape[1], times, 1).mean((1, 3)))
        field_ = field_ + enlarge(off, times, wrap)
    new = np.concatenate([new.clip(0, 255), alpha * full], 2)
    new = pulled_back(np.concatenate([clean, original[..., 3:]], 2), new, wrap, cover[..., 0], own)
    # Some draws show the colour of clear pixels: the original's stays there.
    clear = alpha[..., 0] == 0
    under = np.repeat(np.repeat(original[..., :3], times, 0), times, 1)
    was = np.repeat(np.repeat(cover[..., 0] == 0, times, 0), times, 1)
    new[clear & was, :3] = under[clear & was]
    return new


def model(original, picture, times, wrap, hold, own, colours, reach):
    """Our own model, with outline and depth of its own: the original gives it its colours and, softly, where it is light
    and dark. `hold`: how much of the original's light and dark, seen over some pixels, is taken. `colours` "own": the model's (clothes of people), else the original's for each tone."""
    h, w = original.shape[:2]
    new = np.asarray(Image.fromarray(picture).resize((w * times, h * times), Image.LANCZOS)).astype(np.float32)
    full = max(float(original[..., 3].max()), 1)
    was, now = original[..., 3] > full / 2, shrink(new, h, w)
    both = was & (now[..., 3] > 140)
    clean = filled(original, wrap)
    # As lively as the original, both seen over about three of its pixels; then its colour for each tone.
    grey, seen, cover = luminance(clean), luminance(filled(now, wrap)), both.astype(np.float32)[..., None]

    def spread(a):
        return float((blur(a[..., None] * cover, 0.8, wrap) / np.maximum(blur(cover, 0.8, wrap), 0.2))[both].std())
    slope = float(np.clip(spread(grey) / max(spread(seen), 1), 0.5, 1.3))
    fine = luminance(new)
    mapped = float(grey[was].mean()) + (fine - float(seen[both].mean())) * slope
    order = np.argsort(grey[was])
    steps = np.array_split(order, 8)
    level = np.array([grey[was][i].mean() for i in steps])
    colour = np.stack([np.interp(mapped, level, [(clean[was][i] - grey[was][i][:, None]).mean(0)[c] for i in steps]) for c in range(3)], -1)
    own_colour = (new[..., :3] - fine[..., None]) * slope
    if colours == 'flat':  # a shadow on the road: only the outline is ours, soft as the sun makes it, and as dark as it was
        depth = blur(original[..., 3:], 1.0, wrap) / np.maximum(blur((original[..., 3:] > 0).astype(np.float32), 1.0, wrap), 0.05)
        alpha = blur(new[..., 3:] / 255, times * 0.3, wrap) * enlarge(depth, times, wrap)
        alpha *= min(float(original[..., 3].mean()) / max(float(alpha.mean()), 1e-3), 1.0)
        return np.concatenate([enlarge(clean, times, wrap).clip(0, 255), alpha.clip(0, full)], 2)
    rgb = mapped[..., None] + (own_colour if colours == 'own' else colour + 0.35 * (own_colour - own_colour[fine > 8].mean(0)))
    # Over some pixels the light of the original.
    small = rgb.clip(0, 255).reshape(h, times, w, times, 3).mean((1, 3))
    off = blur((clean - small) * cover, 2.5, wrap) / np.maximum(blur(cover, 2.5, wrap), 0.15)
    rgb = rgb + hold * enlarge(off, times, wrap)
    if own:
        rgb += own * enlarge((clean - small - off) * cover, times, wrap)
    # The game cuts its cards along the original: a leaf far outside it would end in a straight cut.
    near = enlarge(blur(was.astype(np.float32)[..., None], reach, wrap), times, wrap)
    alpha = new[..., 3:] / 255 * (1 if colours == 'own' else np.clip((near - 0.04) * 12, 0, 1))  # people keep heads and feet
    # Clear pixels keep the colour of the leaf beside them, so that no edge turns dark.
    solid = np.concatenate([rgb.clip(0, 255), alpha * 255], 2)
    return np.concatenate([filled(solid, wrap) * (alpha < 0.5) + solid[..., :3] * (alpha >= 0.5), alpha * full], 2)


def svg(path, w, h):
    with tempfile.TemporaryDirectory() as folder:
        out = Path(folder) / 'a.png'
        subprocess.run(['resvg', '-w', str(w), '-h', str(h), str(path), str(out)], check=True, capture_output=True)
        return np.asarray(Image.open(out).convert('RGBA'))


def without_paint(path, w, h):
    """The drawing without its group "paint": what is under it."""
    text = Path(path).read_text()
    start = text.index('<g id="paint"')
    with tempfile.TemporaryDirectory() as folder:
        bare = Path(folder) / 'bare.svg'
        bare.write_text(text[:start] + text[text.index('</g>', start) + 4:])
        return svg(bare, w, h)


def draw(original, path, times, wrap, over=None, gain=1.0, density=1.0, rng=None, least=1.0, own=0.0, wear=0.0, full=0.0):
    h, w = original.shape[:2]
    new = svg(path, w * times, h * times).astype(np.float32)
    if wear:  # paint is gone where the ground stands out, in patches, most of all along its edges
        state = rng.bit_generator.state
        rough = luminance(laid(over[..., :3], density, h * times, w * times, rng, wrap))[..., None]
        rng.bit_generator.state = state
        rough = blur(rough, 0.8, wrap) - blur(rough, times * 1.5, wrap)
        rough /= max(float(rough.std()), 1e-3)
        patch = blur(np.random.default_rng(3).normal(0, 1, rough.shape).astype(np.float32), times * 0.8, wrap)
        rough += 1.2 * patch / max(float(patch.std()), 1e-3)
        bare = without_paint(path, w * times, h * times).astype(np.float32)
        paint = (np.abs(new - bare).max(2, keepdims=True) > 8).astype(np.float32)
        rough += 2.2 * np.clip(1 - 2 * np.abs(blur(paint, times * 0.18, wrap) - 0.5), 0, 1)
        limit = np.quantile(rough[paint > 0], 1 - wear)
        gone = np.clip((rough - limit) * 1.6 + 0.5, 0, 1) * 0.85
        new += (bare - new) * gone
    full = full or float(original[..., 3].max())
    new[..., 3] *= full / 255
    small = shrink(new, h, w)
    hard = edges(small)  # where the drawing changes; what else is hard in the original is dirt and stays
    # The drawing's colours as this original has them: one matrix for all of it.
    use = ~hard & (small[..., 3] > full / 2)
    if use.sum() > 12:
        x = np.c_[small[use][:, :3], np.full(use.sum(), 32.0)]
        keep = np.eye(4, dtype=np.float64) * 40  # stays the drawing's own where the original says nothing
        target = np.r_[original[use][:, :3], keep[:, :3]]
        fit = np.linalg.lstsq(np.r_[x, keep], target, rcond=None)[0]
        flat = np.concatenate([new[..., :3], np.full(new.shape[:2] + (1,), 32.0, np.float32)], 2)
        new[..., :3] = (flat @ fit.astype(np.float32)).clip(0, 255)
    if over is not None:
        new[..., :3] += detail(np.where(hard[..., None], blur(original[..., :3], 2, wrap), original[..., :3]), over, times, wrap, gain, density, rng, least)
    # Dirt and weather of the original, soft, taken between the edges.
    clear = original[..., 3] < 0.07 * full  # says nothing of the colour of what stands beside it
    new = pulled_back(original, new, wrap, np.where(clear, 0, np.where(hard, 0.02, 1.0)).astype(np.float32), own)
    if clear.any():  # from afar the clear is mixed in: it has the colour of the bar beside it
        new[..., :3] = np.where(new[..., 3:] < full / 2, filled(new, wrap), new[..., :3])
    return new


def texture(original, recipe, library):
    """The new picture of `original` (H x W x 4, uint8). `library`: name -> (picture, its pixels for one metre)."""
    if recipe.kind == 'keep':
        return original
    if 'parts' in recipe.options:
        rest = dict(recipe.options)
        out = None
        for n, part in enumerate(rest.pop('parts').split('+')):
            x, y, w, h = map(int, part.split('.'))
            times = fitting(original, recipe.times)
            one = texture(original[y:y + h, x:x + w], Recipe(recipe.key + str(n), recipe.kind, times, recipe.source, rest), library)
            if out is None:
                out = np.repeat(np.repeat(original, times, 0), times, 1)
            out[y * times:(y + h) * times, x * times:(x + w) * times] = one
        return out
    times = fitting(original, recipe.times, recipe.options.get('strip', '').count('+') + 1)
    wrap = recipe.options.get('wrap', 'xy')
    rng = np.random.default_rng(int.from_bytes(recipe.key.encode(), 'little'))
    a = original.astype(np.float32)
    gain = recipe.number('gain', 1)

    def of(name):
        picture, metre = library[name]
        return picture, metre / (recipe.number('size', 32) * times)
    if recipe.kind == 'smooth':
        new = smooth(a, times, wrap, recipe.number('grain', 1), rng)
    elif recipe.kind == 'surface':
        def make(name):
            material, density = of(name)
            return surface(a, material, times, wrap, gain, density, rng, recipe.options.get('way', 'detail'), recipe.number('least', 1),
                           recipe.number('dither', 6), recipe.number('own', 0.8))
        if '+' in recipe.source:  # grass:14+gravel:32
            new = bands(a, [(n, float(e)) for n, e in (part.split(':') for part in recipe.source.split('+'))], times, wrap, rng, make)
        else:
            new = make(recipe.source)
    elif recipe.kind == 'cutout':
        material, density = of(recipe.source)
        new = cutout(a, material, times, recipe.options.get('wrap', 'none'), gain, density, rng, recipe.number('least', 1),
                     recipe.number('dither', 6), recipe.number('own', 0.45),
                     recipe.options.get('way', 'detail'), recipe.number('rough', 1.3))
    elif recipe.kind == 'model':
        new = model(a, library[recipe.source][0], times, recipe.options.get('wrap', 'none'), recipe.number('hold', 0.85), recipe.number('own', 0.0),
                    recipe.options.get('colours', ''), recipe.number('reach', 1))
    elif recipe.kind == 'draw':
        over, density = of(recipe.options['over']) if 'over' in recipe.options else (None, 1.0)
        new = draw(a, recipe.source, times, wrap, over, gain, density, rng, recipe.number('least', 1),
                   recipe.number('own', 0.8 if over is not None else 0), recipe.number('wear', 0), recipe.number('full', 0))
    else:
        raise ValueError(f'{recipe.key}: no kind {recipe.kind}')
    return np.round(new.clip(0, 255)).astype(np.uint8)


def fitting(original, times, pieces=1):
    while max(original.shape[0], original.shape[1] / pieces) * times > MAX_SIDE:
        times //= 2
    return times
