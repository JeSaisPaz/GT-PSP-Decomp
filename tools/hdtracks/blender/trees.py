"""Whole trees, grown leaf by leaf from assets/hdtracks/trees.json and seen from the side, lit from the upper left.

  blender -b --factory-startup -P trees.py -- TREES.json OUT NAME...

The numbers of trees.json are ours, set by eye after the original: `lobes` (x, y, half width, half height) or for firs
`profile` (y, width left, width right), in pixels of the original from its upper left corner. One unit here is one of them.
"""
import json
import math
import sys
from pathlib import Path

import bpy
import numpy as np
from mathutils import Euler

sys.path.insert(0, str(Path(__file__).parent))
from materials import fresh  # noqa: E402


def unit(v):
    return v / np.maximum(np.linalg.norm(v, axis=-1, keepdims=True), 1e-6)


def mesh_of(s, name, points, faces, colours, through):
    mesh = bpy.data.meshes.new(name)
    mesh.vertices.add(len(points))
    mesh.vertices.foreach_set('co', points.astype(np.float32).ravel())
    n = faces.shape[1]
    mesh.loops.add(faces.size)
    mesh.loops.foreach_set('vertex_index', faces.astype(np.int32).ravel())
    mesh.polygons.add(len(faces))
    mesh.polygons.foreach_set('loop_start', np.arange(0, faces.size, n, dtype=np.int32))
    mesh.update(calc_edges=True)
    paint = mesh.color_attributes.new('paint', 'FLOAT_COLOR', 'POINT')
    paint.data.foreach_set('color', np.c_[colours, np.ones(len(colours))].astype(np.float32).ravel())
    m = bpy.data.materials.new(name)
    m.use_nodes = True
    nodes, links = m.node_tree.nodes, m.node_tree.links
    source, bsdf, out = nodes.new('ShaderNodeVertexColor'), nodes['Principled BSDF'], nodes['Material Output']
    source.layer_name = 'paint'
    links.new(source.outputs[0], bsdf.inputs['Base Color'])
    bsdf.inputs['Roughness'].default_value = 0.55
    if through:  # light comes through a leaf
        glow, mix = nodes.new('ShaderNodeBsdfTranslucent'), nodes.new('ShaderNodeMixShader')
        links.new(source.outputs[0], glow.inputs[0])
        mix.inputs[0].default_value = 0.35
        links.new(bsdf.outputs[0], mix.inputs[1])
        links.new(glow.outputs[0], mix.inputs[2])
        links.new(mix.outputs[0], out.inputs['Surface'])
    mesh.materials.append(m)
    o = bpy.data.objects.new(name, mesh)
    s.collection.objects.link(o)


def leaves(s, at, along, up, length, wide, colour, name='leaves'):
    """A pointed oval each, folded along its middle."""
    across = unit(np.cross(along, up))
    up = np.cross(across, along)
    l, w = length[:, None], wide[:, None]
    points = np.stack([at, at + along * l * 0.35 + across * w + up * w * 0.4, at + along * l * 0.75 + across * w * 0.6 + up * w * 0.2,
                       at + along * l - up * l * 0.12, at + along * l * 0.75 - across * w * 0.6 + up * w * 0.2,
                       at + along * l * 0.35 - across * w + up * w * 0.4], 1)
    start = (np.arange(len(at)) * 6)[:, None, None]
    faces = (start + np.array([[0, 1, 2, 3], [0, 3, 4, 5]])).reshape(-1, 4)
    mesh_of(s, name, points.reshape(-1, 3), faces, np.repeat(colour, 6, 0), True)


def limbs(s, ways, dark=(0.075, 0.055, 0.04)):
    """Tapering tubes along ways of (point, radius)."""
    points, faces, colours, n = [], [], [], 7
    turn = np.linspace(0, 2 * np.pi, n, endpoint=False)
    for way in ways:
        p, r = np.array([w[0] for w in way], float), np.array([w[1] for w in way], float)
        ahead = unit(np.gradient(p, axis=0))
        side = unit(np.cross(ahead, np.array([0.1, 1, 0.05])))
        other = np.cross(ahead, side)
        ring = p[:, None] + r[:, None, None] * (np.cos(turn)[None, :, None] * side[:, None] + np.sin(turn)[None, :, None] * other[:, None])
        first = sum(len(q) for q in points)
        points.append(ring.reshape(-1, 3))
        i, j = np.meshgrid(np.arange(len(p) - 1), np.arange(n), indexing='ij')
        k = (j + 1) % n
        faces.append(first + np.stack([i * n + j, i * n + k, (i + 1) * n + k, (i + 1) * n + j], -1).reshape(-1, 4))
        colours.append(np.tile(dark, (len(p) * n, 1)) * np.random.default_rng(len(points)).uniform(0.7, 1.4, (len(p) * n, 1)))
    if points:
        mesh_of(s, 'limbs', np.concatenate(points), np.concatenate(faces), np.concatenate(colours), False)


def bent(a, b, ra, rb, rng, steps=9, sag=0.05):
    a, b = np.array(a, float), np.array(b, float)
    t = np.linspace(0, 1, steps)[:, None]
    way = a + (b - a) * t
    size = np.linalg.norm(b - a)
    way += np.sin(np.pi * t) * rng.normal(0, 0.06, 3) * size
    way[:, 2] -= (np.sin(np.pi * t) * sag * size)[:, 0]  # first out, then up
    return list(zip(way, ra + (rb - ra) * t[:, 0]))


def green(rng, n, hue=(0.10, 0.145, 0.035)):
    c = np.array(hue) * rng.uniform(0.65, 1.4, (n, 1))
    return c * (1 + rng.normal(0, 0.09, (n, 3)))


def leafy(s, tree, rng):
    w, h = tree['size']
    lobes = np.array(tree['lobes'], float)
    if tree.get('round'):  # goes on at the other side
        lobes = np.concatenate([lobes + [d, 0, 0, 0] for d in (-w, 0, w)])
    centre = np.c_[lobes[:, 0], np.zeros(len(lobes)), h - lobes[:, 1]]
    size = np.c_[lobes[:, 2], (lobes[:, 2] + lobes[:, 3]) / 2, lobes[:, 3]]
    # Lobes in the middle of the crown come forward, those at its edge stand back: a round crown, not a wall.
    mid, far = centre[:, 0].mean() if not tree.get('round') else w / 2, max(np.ptp(lobes[:, 0]) / 2, 1)
    from_mid = np.clip(np.abs(centre[:, 0] - mid) / far, 0, 1) if not tree.get('round') else rng.uniform(0, 1, len(lobes))
    centre[:, 1] = -np.sqrt(1 - from_mid ** 2 * 0.99) * far * 0.6 + rng.normal(0, 2, len(lobes))
    unit_leaf, thin = tree.get('leaf', 0.72), tree.get('thin', 1)
    at, out, bright = [], [], []
    tips = []
    for c, r in zip(centre, size):
        # A lobe is a heap of twigs, each a small dome of leaves; more of them above than below.
        n = max(int(1.5 * thin * (r[0] * r[2] + r[0] * r[1]) / 2.2), 8)
        d = unit(rng.normal(0, 1, (n, 3)) + [0, -0.35, 0.25])
        deep = np.where(rng.random((n, 1)) < 0.16, rng.uniform(0.95, 1.22, (n, 1)), rng.uniform(0.5, 0.92, (n, 1)))  # some stand out
        twig = c + d * r * deep
        tips.append(twig[rng.choice(n, min(n, 7), replace=False)])
        big = rng.uniform(0.7, 1.9, n) * min(1, r.min() / 5) ** 0.5 * np.where(deep[:, 0] > 0.94, 0.6, 1)
        for p, q, a, tone in zip(twig, d, big, rng.uniform(0.8, 1.2, n)):
            m = int(34 * a * a) + 4
            e = unit(rng.normal(0, 1, (m, 3)) + q * 0.7 + [0, 0, 0.3])
            at.append(p + e * a * rng.uniform(0.3, 1.25, (m, 1)) * [1.2, 1.2, 0.7])
            out.append(unit(e + q * 0.4))
            bright.append(np.full(m, tone))
    at, out, bright = np.concatenate(at), np.concatenate(out), np.concatenate(bright)
    n = len(at)
    print('TREE leaves', n)
    length = rng.uniform(0.75, 1.2, n) * unit_leaf
    leaves(s, at, unit(out + rng.normal(0, 0.55, (n, 3)) + [0, 0, -0.25]), unit(out * 0.6 + [0, -0.25, 0.8] + rng.normal(0, 0.45, (n, 3))),
           length, length * rng.uniform(0.24, 0.34, n), green(rng, n) * bright[:, None])
    if tree.get('core'):  # the dark inside, so that no sky shows through a thick crown
        for c, r in zip(centre, size):
            bpy.ops.mesh.primitive_uv_sphere_add(location=c + [0, 1, 0], segments=24, ring_count=16)
            o = bpy.context.object
            o.scale = r * tree['core']
            o.data.materials.append(bpy.data.materials.get('core') or bpy.data.materials.new('core'))
        m = bpy.data.materials['core']
        m.use_nodes = True
        m.node_tree.nodes['Principled BSDF'].inputs['Base Color'].default_value = (0.012, 0.018, 0.006, 1)
        m.node_tree.nodes['Principled BSDF'].inputs['Roughness'].default_value = 1
    if 'trunk' in tree:
        wide = tree['wide']
        line = [np.array([x, 0, h - y]) for x, y in tree['trunk']]
        ways = [[(p, wide * (1.15 if i == 0 else 1 - 0.2 * i / len(line))) for i, p in enumerate(line)]]
        for c, near in zip(centre, tips):
            fork = line[-1] + (line[-2] - line[-1]) * (rng.uniform(0, 0.4) if c[2] > line[-1][2] else rng.uniform(0.5, 1))
            end = c - [0, 0, 0.4 * (c[2] - fork[2]) if c[2] > fork[2] else 0] * np.array([1, 1, 0.3])
            ways.append(bent(fork, end, wide * 0.5, 0.22, rng))
            ways += [bent(end, t, 0.2, 0.05, rng, 5) for t in near]
        limbs(s, ways)


def fir(s, tree, rng):
    w, h = tree['size']
    profile = np.array(tree['profile'], float)
    x = tree['trunk'][0][0]
    top, low = profile[0, 0], profile[-1, 0]
    at, along, up, tone, ways = [], [], [], [], []
    y = top + 0.8
    while y < low:
        left, right = np.interp(y, profile[:, 0], profile[:, 1]), np.interp(y, profile[:, 0], profile[:, 2])
        count = rng.integers(5, 10)
        for turn in np.linspace(0, 2 * np.pi, count, endpoint=False) + rng.uniform(0, 6):
            reach = (right if np.cos(turn) > 0 else left) * rng.choice([rng.uniform(0.6, 0.9), rng.uniform(0.9, 1.04)])
            tilt = rng.normal(0, 0.09)
            if reach < 0.6:
                continue
            out = np.array([np.cos(turn), np.sin(turn), 0])
            t = np.linspace(0.04, 1, max(int(reach * 1.8), 4))
            z = (h - y) + reach * ((0.10 + tilt) * t - 0.36 * t ** 2 + 0.18 * t ** 4) + rng.normal(0, 0.9) * min(1, reach / 8)
            way = np.array([x, 0, 0]) + out * (reach * t)[:, None] + np.c_[0 * t, 0 * t, z]
            ways.append([(p, r) for p, r in zip(way, 0.22 * (1 - t) * min(reach / 8, 1) + 0.03)])
            shade = rng.uniform(0.8, 1.2)
            across = np.array([-out[1], out[0], 0])
            for p, u in zip(way, t):
                long = min(4.2, reach * 0.42 + 0.6) * (1 - u) ** 0.8 * rng.uniform(0.6, 1.2) + 0.35
                for sign in (-1, 1, 0):  # twigs to both sides and the tip
                    lead = unit(out * (0.75 if sign else 1) + across * sign * rng.uniform(0.7, 1.1) + [0, 0, rng.uniform(-0.35, 0.05)])
                    m = max(int(long * 13), 5)
                    v = rng.uniform(0, 1, (m, 1))
                    at.append(p + lead * v * long + [0, 0, -0.12 * long] * v ** 2)
                    e = unit(rng.normal(0, 1, (m, 3)) * [1, 1, 0.75] + [0, 0, 0.35])
                    along.append(unit(lead * 0.9 + e))
                    up.append(e)
                    tone.append(np.full(m, shade) * (0.8 + 0.5 * v[:, 0]))
        y += rng.uniform(0.8, 2.3) * (0.6 + 0.4 * min(1, (y - top) / 12))
    at, along, up, tone = map(np.concatenate, (at, along, up, tone))
    n = len(at)
    print('TREE needles', n)
    length = rng.uniform(0.45, 0.85, n)
    leaves(s, at, along, up, length, np.full(n, 0.055), green(rng, n, (0.085, 0.13, 0.04)) * tone[:, None])
    wide = tree['wide']
    limbs(s, ways + [[(np.array([x, 0, h - y]), max(wide * (y - top) / (h - top), 0.08)) for y in np.linspace(h, top, 20)]])


def bare(s, tree, rng):
    """A tree in winter: each limb forks, thinner and shorter, until it is a twig."""
    w, h = tree['size']
    ways = []

    def limb(at, ahead, long, wide, left):
        way, p = [(at, wide)], at
        for i in range(6):
            ahead = unit(ahead + rng.normal(0, 0.11, 3) * [1, 0.7, 1] + [0, 0, 0.05])
            p = p + ahead * long / 6
            way.append((p, wide * (1 - 0.4 * (i + 1) / 6)))
            if left and i in (2, 4) and rng.random() < 0.85:
                side = unit(ahead + unit(rng.normal(0, 1, 3) * [1, 0.5, 0.5]) * rng.uniform(0.6, 0.95))
                limb(p, side, long * rng.uniform(0.5, 0.72), wide * 0.5, left - 1)
        ways.append(way)
        if left:
            for _ in range(2):
                limb(p, unit(ahead + rng.normal(0, 0.42, 3) * [1, 0.6, 0.6]), long * rng.uniform(0.6, 0.8), wide * 0.55, left - 1)
    x = tree['trunk'][0][0]
    trunk = [(np.array([x - 1.5 * t, 0, h * 0.86 * t]), tree['wide'] * (1 - 0.75 * t)) for t in np.linspace(0, 1, 14)]
    ways.append(trunk)
    for row, lean, long in tree['limbs']:  # where a limb leaves the trunk, to which side, how long
        at = trunk[min(int((h - row) / (h * 0.86) * 13), 13)]
        limb(at[0], unit(np.array([math.sin(math.radians(lean)), rng.normal(0, 0.25), math.cos(math.radians(lean))])), long, at[1] * 0.6, 3)
    limbs(s, ways, (0.05, 0.042, 0.036))


def main():
    trees, out, *names = sys.argv[sys.argv.index('--') + 1:]
    trees, out = json.loads(Path(trees).read_text()), Path(out).resolve()
    out.mkdir(parents=True, exist_ok=True)
    for name in names or trees:
        tree = trees[name]
        w, h = tree['size']
        s, camera = fresh(max(w, h), 16, True)
        s.render.resolution_x, s.render.resolution_y = w * tree['times'], h * tree['times']
        s.cycles.samples = 96
        s.cycles.transparent_max_bounces = 16
        camera.location, camera.rotation_euler = (w / 2, -200, h / 2), (math.radians(90), 0, 0)
        lamp = bpy.data.objects.new('sun', bpy.data.lights.new('sun', 'SUN'))
        lamp.data.energy, lamp.data.angle = 4.5, math.radians(3)
        lamp.rotation_euler = Euler((math.radians(38), math.radians(-28), 0))
        s.collection.objects.link(lamp)
        s.world.node_tree.nodes['Background'].inputs[1].default_value = 0.6
        (bare if 'limbs' in tree else fir if 'profile' in tree else leafy)(s, tree, np.random.default_rng(11))
        s.render.filepath = str(out / f'{name}.png')
        bpy.ops.render.render(write_still=True)
        print('MADE', name)


if __name__ == "__main__":
    main()
