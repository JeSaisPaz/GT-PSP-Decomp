"""Our materials for the tracks, seen straight on, repeating on both sides, lit softly from the upper left.

  blender -b --factory-startup -P materials.py -- SOURCES OUT NAME...

SOURCES: where fetch.py put the scans and models of sources.tsv. Writes OUT/NAME.png (RGBA) and its line in
OUT/library.tsv: name, file, pixels for one metre. Colour hardly matters, the original gives it; light and form do.
"""
import math
import random
import sys
from pathlib import Path

import bpy
import numpy as np
from mathutils import Euler, Vector

# name: (asset, metres of one repeat, pixels a side, height of the relief in metres)
SCANS = {
    'asphalt': ('asphalt_track', 2.0, 4096, 0.012),
    'rock': ('rock_face_03', 2.7, 4096, 0.3),
    'cliff': ('marble_cliff_04', 12.66, 4096, 1.6),
    'gravel': ('gravel_floor', 2.25, 4096, 0.03),
    'earth': ('dirt_floor', 2.07, 4096, 0.03),
    'concrete': ('concrete_floor_02', 2.0, 4096, 0.01),
}


def fresh(side, pixels, clear):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    s = bpy.context.scene
    s.render.engine = 'CYCLES'
    p = bpy.context.preferences.addons['cycles'].preferences
    for kind in ('OPTIX', 'CUDA'):
        try:
            p.compute_device_type = kind
            p.get_devices()
        except TypeError:
            continue
        for d in p.devices:
            d.use = d.type == kind
        if any(d.use for d in p.devices):
            s.cycles.device = 'GPU'
            break
    s.cycles.samples = 64
    s.cycles.use_denoising = True
    s.render.resolution_x = s.render.resolution_y = pixels
    s.render.film_transparent = clear
    s.render.image_settings.color_mode = 'RGBA'
    s.view_settings.view_transform = 'Standard'
    s.world = bpy.data.worlds.new('sky')
    s.world.use_nodes = True
    s.world.node_tree.nodes['Background'].inputs[0].default_value = (0.75, 0.85, 1, 1)
    s.world.node_tree.nodes['Background'].inputs[1].default_value = 0.8
    camera = bpy.data.objects.new('camera', bpy.data.cameras.new('camera'))
    camera.data.type = 'ORTHO'
    camera.data.ortho_scale = side
    camera.data.clip_end = 1000
    s.collection.objects.link(camera)
    s.camera = camera
    return s, camera


def sun(s, elevation, strength=3.0, towards=(0, 0, 0)):
    """From the upper left of the picture; `towards` turns it with a camera that does not look down."""
    lamp = bpy.data.objects.new('sun', bpy.data.lights.new('sun', 'SUN'))
    lamp.data.energy = strength
    lamp.data.angle = math.radians(12)
    lamp.rotation_euler = Euler((math.radians(-(90 - elevation)) * 0.7, math.radians(-(90 - elevation)) * 0.7, 0))
    if any(towards):
        lamp.rotation_euler = Euler(towards)
    s.collection.objects.link(lamp)


def picture(sources, asset, part, colour):
    image = bpy.data.images.load(str(next((sources / asset).glob(f'{asset}_{part}_*'))))
    image.colorspace_settings.name = 'sRGB' if colour else 'Non-Color'
    return image


def scan(sources, name):
    asset, side, pixels, relief = SCANS[name]
    s, camera = fresh(side, pixels, False)
    camera.location = (0, 0, 20)
    sun(s, 50)
    bpy.ops.mesh.primitive_grid_add(size=side * 1.5, x_subdivisions=1500, y_subdivisions=1500)
    plane = bpy.context.object
    m = bpy.data.materials.new(name)
    m.use_nodes = True
    m.displacement_method = 'BOTH'
    nodes, links = m.node_tree.nodes, m.node_tree.links
    bsdf, out = nodes['Principled BSDF'], nodes['Material Output']
    where, mapping = nodes.new('ShaderNodeTexCoord'), nodes.new('ShaderNodeMapping')
    mapping.inputs['Scale'].default_value = (1 / side,) * 3
    links.new(where.outputs['Object'], mapping.inputs[0])

    def node(part, colour):
        n = nodes.new('ShaderNodeTexImage')
        n.image = picture(sources, asset, part, colour)
        links.new(mapping.outputs[0], n.inputs[0])
        return n
    links.new(node('diff', True).outputs[0], bsdf.inputs['Base Color'])
    bsdf.inputs['Roughness'].default_value = 0.9
    height = nodes.new('ShaderNodeDisplacement')
    height.inputs['Scale'].default_value = relief
    links.new(node('disp', False).outputs[0], height.inputs['Height'])
    links.new(height.outputs[0], out.inputs['Displacement'])
    plane.data.materials.append(m)
    return s, pixels / side


def models(sources, asset):
    with bpy.data.libraries.load(str(next((sources / asset).glob('*.blend')))) as (there, here):
        here.objects = there.objects
    return [o for o in here.objects if o and o.type == 'MESH']


def grass(sources, name):
    """A mown lawn: blade by blade, our own model, the same on both sides of an edge."""
    side, pixels, count = 1.2, 2048, 70000
    s, camera = fresh(side, pixels, False)
    camera.location = (0, 0, 20)
    sun(s, 40)
    rng = np.random.default_rng(7)
    root = np.c_[rng.uniform(-side / 2, side / 2, (count, 2)), np.zeros(count)]
    # Tufts lean together, as mown grass lies in patches.
    lie = np.stack([np.sin(2 * np.pi * (root[:, i] * k + root[:, 1 - i] * m) / side + p)
                    for i, k, m, p in ((0, 3, 2, 0.3), (1, 4, -3, 1.1))], 1)
    turn = np.arctan2(lie[:, 1], lie[:, 0]) + rng.normal(0, 1.1, count)
    length, lean, wide = rng.uniform(0.02, 0.05, count), rng.uniform(0.35, 1.25, count), rng.uniform(0.0016, 0.0032, count)
    ahead, across = np.c_[np.cos(turn), np.sin(turn), 0 * turn], np.c_[-np.sin(turn), np.cos(turn), 0 * turn]
    points = []
    for t, w in ((0, 1), (0.4, 0.95), (0.75, 0.65), (1, 0.08)):
        bend = lean * (0.35 + 0.65 * t)
        middle = root + ahead * (length * t * np.sin(bend))[:, None]
        middle[:, 2] = length * t * np.cos(bend)
        points += [middle - across * (wide * w)[:, None], middle + across * (wide * w)[:, None]]
    points = np.stack(points, 1).reshape(-1, 3)
    start = (np.arange(count) * 8)[:, None, None]
    faces = (start + np.array([[0, 1, 3, 2], [2, 3, 5, 4], [4, 5, 7, 6]])).reshape(-1, 4)
    mesh = bpy.data.meshes.new('blades')
    mesh.from_pydata(points.tolist(), [], faces.tolist())
    green, straw = np.array([0.10, 0.17, 0.035]), np.array([0.30, 0.25, 0.10])
    dry = (rng.random(count) < 0.09)[:, None]
    colour = np.where(dry, straw, green) * rng.uniform(0.6, 1.45, (count, 1))
    paint = mesh.color_attributes.new('paint', 'FLOAT_COLOR', 'POINT')
    paint.data.foreach_set('color', np.c_[np.repeat(colour, 8, 0), np.ones(count * 8)].astype(np.float32).ravel())
    m = bpy.data.materials.new('blade')
    m.use_nodes = True
    nodes, links = m.node_tree.nodes, m.node_tree.links
    source = nodes.new('ShaderNodeVertexColor')
    source.layer_name = 'paint'
    links.new(source.outputs[0], nodes['Principled BSDF'].inputs['Base Color'])
    nodes['Principled BSDF'].inputs['Roughness'].default_value = 0.6
    mesh.materials.append(m)
    for dx in (-side, 0, side):
        for dy in (-side, 0, side):
            o = bpy.data.objects.new('g', mesh)
            o.location = (dx, dy, 0)
            s.collection.objects.link(o)
    bpy.ops.mesh.primitive_plane_add(size=side * 2)
    soil = bpy.data.materials.new('soil')
    soil.use_nodes = True
    soil.node_tree.nodes['Principled BSDF'].inputs['Base Color'].default_value = (0.03, 0.03, 0.012, 1)
    bpy.context.object.data.materials.append(soil)
    return s, pixels / side


def foliage(sources, name):
    """A wall of crowns seen from the side: leaves, twigs, the dark between them, and holes."""
    side, pixels = 4.0, 2048
    s, camera = fresh(side, pixels, True)
    camera.location, camera.rotation_euler = (0, -60, 0), (math.radians(90), 0, 0)
    sun(s, 0, 4.0, (math.radians(35), math.radians(-25), 0))
    rng = random.Random(5)
    trees = models(sources, 'tree_small_02')
    tree = max(trees, key=lambda o: len(o.data.polygons))
    low, high = (Vector([f(c[i] for c in tree.bound_box) for i in range(3)]) for f in (min, max))
    crown = Vector(((low.x + high.x) / 2, (low.y + high.y) / 2, low.z + (high.z - low.z) * 0.72))
    print('TREE', tree.name, tuple(round(v, 2) for v in high - low), len(tree.data.polygons))
    nothing = bpy.data.materials.new('nothing')  # trunks and twigs are no leaves
    nothing.use_nodes = True
    nodes = nothing.node_tree.nodes
    nothing.node_tree.links.new(nodes.new('ShaderNodeBsdfTransparent').outputs[0], nodes['Material Output'].inputs[0])
    for n, slot in enumerate(tree.data.materials):
        print('TREE material', n, slot.name)
        if not any(word in slot.name.lower() for word in ('leaf', 'leaves')):
            tree.data.materials[n] = nothing
    for _ in range(26):
        x, z, y, turn = rng.uniform(0, side), rng.uniform(0, side), rng.uniform(-1, 7), rng.uniform(0, 6.3)
        for dx in (-side, 0, side):
            for dz in (-side, 0, side):
                o = bpy.data.objects.new('t', tree.data)
                o.rotation_euler = (0, 0, turn)
                at = Vector((x + dx - side / 2, y, z + dz - side / 2))
                o.location = at - Euler(o.rotation_euler).to_matrix() @ crown
                s.collection.objects.link(o)
    return s, pixels / side


def main():
    sources, out, *names = sys.argv[sys.argv.index('--') + 1:]
    sources, out = Path(sources).resolve(), Path(out).resolve()
    out.mkdir(parents=True, exist_ok=True)
    for name in names:
        make = {'grass': grass, 'foliage': foliage}.get(name, scan)
        s, metre = make(sources, name)
        s.render.filepath = str(out / f'{name}.png')
        bpy.ops.render.render(write_still=True)
        table = out / 'library.tsv'
        lines = [line for line in (table.read_text().splitlines() if table.exists() else []) if line.split('\t')[0] != name]
        table.write_text('\n'.join([*lines, f'{name}\t{name}.png\t{metre:g}']) + '\n')
        print('MADE', name, metre)


if __name__ == "__main__":
    main()
