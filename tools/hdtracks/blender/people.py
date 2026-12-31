"""Spectators, dressed and posed from assets/hdtracks/people.json, seen from the front, lit as the trees are.

  BLENDER_USER_RESOURCES=... blender -b -P people.py -- PEOPLE.json DATA PRINTS OUT NAME...

Needs MPFB 2.0.18 installed and its asset packs unpacked in DATA (tools/hdtracks/README.md); all of them CC0. A person:
[middle x, row of the top of the head, pose, sex, shirt colour, trousers, their colour, skin, hair, turn in degrees, 1 = in front,
what they wear and hold], in pixels of the original; the feet stand on its lower edge. Places and colours are ours, set by eye after the original.
"""
import json
import math
import sys
from pathlib import Path

import bmesh
import bpy
import numpy as np
from mathutils import Euler, Matrix, Vector

COLOURS = {'white': (0.72, 0.70, 0.70), 'grey': (0.27, 0.25, 0.28), 'black': (0.022, 0.018, 0.022), 'blue': (0.05, 0.11, 0.32),
           'lightblue': (0.26, 0.32, 0.55), 'navy': (0.03, 0.03, 0.07), 'red': (0.50, 0.015, 0.03), 'maroon': (0.20, 0.045, 0.04),
           'yellow': (0.78, 0.42, 0.04), 'teal': (0.05, 0.26, 0.27), 'tan': (0.48, 0.28, 0.10), 'peach': (0.75, 0.33, 0.20),
           'cream': (0.85, 0.62, 0.38), 'jeans': (0.09, 0.12, 0.24), 'khaki': (0.27, 0.19, 0.15), 'brown': (0.10, 0.05, 0.04)}
SHIRTS = {'m': ('elvs_crude_t-shirt_male', 'namuhekam_male_polo_shirt'), 'f': ('joepal_crude_t-shirt_female', 'toigo_basic_tucked_t-shirt')}
TROUSERS = {'long': 'cortu_cargo_pants', 'short': 'cortu_jeans_shorts'}


def service(module, name):
    return next(getattr(m, name) for k, m in list(sys.modules.items()) if k.endswith('mpfb.services.' + module))


def printed(o, picture, grown):
    """Lays a picture over the front of a shirt, as it hangs before the pose. Returns the picture."""
    layer = o.data.uv_layers.new(name='print')
    for loop in o.data.loops:
        p = o.data.vertices[loop.vertex_index].co
        layer.data[loop.index].uv = (min(max(p.x / grown / 0.44 + 0.5, 0.01), 0.99), min(max((p.z / grown - 0.86) / 0.56, 0.01), 0.99))
    return bpy.data.images.load(str(picture), check_existing=True)


def dyed(o, colour, picture=None):
    """The cloth keeps its folds and seams, not its colour or print."""
    for slot in o.material_slots:
        nodes, links = slot.material.node_tree.nodes, slot.material.node_tree.links
        for bsdf in [n for n in nodes if n.type == 'BSDF_PRINCIPLED']:
            entry = bsdf.inputs['Base Color']
            if not entry.is_linked:
                entry.default_value = (*colour, 1)
                continue
            images = [n.image for n in nodes if n.type == 'TEX_IMAGE' and n.image and n.image.colorspace_settings.name == 'sRGB']
            middle = 0.3
            if images:
                p = np.array(images[0].pixels[:], np.float32).reshape(-1, 4)
                middle = max(float(((p[p[:, 3] > 0.5][:, :3].mean(1)) ** 2.2).mean()), 0.01)
            grey, times = nodes.new('ShaderNodeRGBToBW'), nodes.new('ShaderNodeVectorMath')
            times.operation = 'SCALE'
            times.inputs[0].default_value = colour
            part = nodes.new('ShaderNodeMath')
            part.operation = 'MULTIPLY_ADD'  # half of its contrast: prints fade, folds stay
            part.inputs[1].default_value, part.inputs[2].default_value = 0.5 / middle, 0.5
            links.new(entry.links[0].from_socket, grey.inputs[0])
            if picture:
                place, sheet = nodes.new('ShaderNodeUVMap'), nodes.new('ShaderNodeTexImage')
                place.uv_map, sheet.image = 'print', picture
                links.new(place.outputs[0], sheet.inputs[0])
                links.new(sheet.outputs[0], times.inputs[0])
            links.new(grey.outputs[0], part.inputs[0])
            links.new(part.outputs[0], times.inputs['Scale'])
            links.new(times.outputs[0], entry)


def underneath(body, shirt, trousers, below):
    """Where a pose pushes the skin through the cloth it has the colour of the cloth."""
    high = max(v.co.z for v in body.data.vertices)
    bare = 0.30 if trousers == 'short' else 0.075
    for colour, low, top, wide in ((below, bare, 0.55, 0.125), (shirt, 0.55, 0.79, 0.105)):
        m = bpy.data.materials.new('under')
        m.use_nodes = True
        m.node_tree.nodes['Principled BSDF'].inputs['Base Color'].default_value = (*COLOURS[colour], 1)
        m.node_tree.nodes['Principled BSDF'].inputs['Roughness'].default_value = 0.9
        body.data.materials.append(m)
        for f in body.data.polygons:
            c = f.center / high
            if low < c.z < top and abs(c.x) < wide or colour == shirt and 0.70 < c.z < 0.80 and abs(c.x) < 0.13:
                f.material_index = len(body.data.materials) - 1


def thing(points, faces, colour, picture=None, uv=None):
    mesh = bpy.data.meshes.new('thing')
    mesh.from_pydata([tuple(p) for p in points], [], [tuple(f) for f in faces])
    m = bpy.data.materials.new('thing')
    m.use_nodes = True
    bsdf = m.node_tree.nodes['Principled BSDF']
    bsdf.inputs['Base Color'].default_value = (*COLOURS[colour], 1)
    bsdf.inputs['Roughness'].default_value = 0.7
    if picture:
        layer = mesh.uv_layers.new(name='print')
        for loop in mesh.loops:
            layer.data[loop.index].uv = uv[loop.vertex_index]
        sheet = m.node_tree.nodes.new('ShaderNodeTexImage')
        sheet.image = bpy.data.images.load(str(picture), check_existing=True)
        m.node_tree.links.new(sheet.outputs[0], bsdf.inputs['Base Color'])
    mesh.materials.append(m)
    o = bpy.data.objects.new('thing', mesh)
    bpy.context.scene.collection.objects.link(o)
    return o


def shape(kind, at, size, colour, turn=(0, 0, 0), keep=None):
    """A ball, box or drum of these half sizes; `keep` says which of its points stay."""
    b = bmesh.new()
    if kind == 'ball':
        bmesh.ops.create_uvsphere(b, u_segments=28, v_segments=16, radius=1)
    elif kind == 'box':
        bmesh.ops.create_cube(b, size=2)
    else:
        bmesh.ops.create_cone(b, cap_ends=True, segments=24, radius1=1, radius2=1, depth=2)
    if keep:
        bmesh.ops.delete(b, geom=[v for v in b.verts if not keep(v.co)], context='VERTS')
    place = Matrix.Translation(at) @ Euler(turn).to_matrix().to_4x4() @ Matrix.Diagonal((*size, 1))
    points = [place @ v.co for v in b.verts]
    b.verts.index_update()
    faces = [[v.index for v in f.verts] for f in b.faces]
    b.free()
    return thing(points, faces, colour)


def tube(way, thick, colour):
    points, faces = [], []
    for p in way:
        points += [Vector(p) + thick * Vector((math.cos(a), 0.5 * math.sin(a), math.sin(a))) for a in np.linspace(0, 2 * math.pi, 6, endpoint=False)]
    for i in range(len(way) - 1):
        faces += [(i * 6 + j, i * 6 + (j + 1) % 6, i * 6 + 6 + (j + 1) % 6, i * 6 + 6 + j) for j in range(6)]
    return thing(points, faces, colour)


def cloth(picture, x, z, y, w, h, wave):
    """A flag or banner: x, z is its upper left corner in the picture."""
    n, m = 24, 8
    points = [(x + w * i / n, y + wave * math.sin(9 * i / n + 0.8 * j / m), z - h * j / m - 0.25 * wave * math.sin(6 * i / n)) for j in range(m + 1) for i in range(n + 1)]
    faces = [(j * (n + 1) + i, j * (n + 1) + i + 1, (j + 1) * (n + 1) + i + 1, (j + 1) * (n + 1) + i) for j in range(m) for i in range(n)]
    return thing(points, faces, 'white', picture, [(i / n, 1 - j / m) for j in range(m + 1) for i in range(n + 1)])


def worn(rig, gear, head, grown, prints, h, front):
    """Built on the figure as it stands before the pose, then moved with the bone it hangs on."""
    def on(bone, parts):
        b = rig.pose.bones[bone]
        move = rig.matrix_world @ b.matrix @ b.bone.matrix_local.inverted()
        for o in parts:
            o.matrix_world = move @ (o.matrix_world if bone == 'head' else Matrix.Scale(grown, 4))
    (wide, deep, middle, top) = head
    if 'cap' in gear:
        main, brim = gear['cap']
        on('head', [shape('ball', (0, middle, top - 0.085), (wide + 0.026, deep + 0.028, 0.115), main, keep=lambda p: p.z > -0.05),
                    shape('ball', (0, middle - deep - 0.02, top - 0.088), (wide * 0.95, 0.085, 0.012), brim, turn=(0.18, 0, 0)),
                    shape('ball', (0, middle - deep - 0.002, top - 0.04), (0.035, 0.018, 0.028), brim)])
    if 'ears' in gear:
        arch = [((wide + 0.035) * math.cos(a), middle, top - 0.09 + 0.13 * math.sin(a)) for a in np.linspace(0, math.pi, 15)]
        on('head', [tube(arch, 0.014, 'black')] + [shape('drum', (s * (wide + 0.028), middle, top - 0.115), (0.045, 0.045, 0.026), gear['ears'], turn=(0, math.pi / 2, 0)) for s in (-1, 1)])
    if 'scarf' in gear:
        ring = [(0.085 * math.sin(a), 0.005 - 0.095 * math.cos(a), 1.395) for a in np.linspace(0, 2 * math.pi, 17)]
        on('neck01', [tube(ring, 0.027, gear['scarf'][0])])
        on('spine01', [shape('box', (0.06 - 0.003 * i, -0.118 - 0.008 * i, 1.35 - 0.05 * i), (0.034, 0.008, 0.025), gear['scarf'][i % 2]) for i in range(6)])
    if 'camera' in gear:
        on('spine01', [shape('box', (0, -0.215, 1.10), (0.075, 0.035, 0.05), 'black'), shape('drum', (0, -0.28, 1.10), (0.04, 0.04, 0.05), 'grey', turn=(math.pi / 2, 0, 0)),
                       tube([(-0.075, -0.2, 1.13), (-0.09, -0.15, 1.28), (-0.07, -0.03, 1.42)], 0.011, 'black'), tube([(0.075, -0.2, 1.13), (0.09, -0.15, 1.28), (0.07, -0.03, 1.42)], 0.011, 'black')])
    if 'pass' in gear:
        on('spine01', [shape('box', (0, -0.18, 1.08), (0.042, 0.006, 0.06), 'yellow'), tube([(0, -0.175, 1.14), (-0.06, -0.14, 1.28), (-0.07, -0.03, 1.42)], 0.009, 'red'),
                       tube([(0, -0.175, 1.14), (0.06, -0.14, 1.28), (0.07, -0.03, 1.42)], 0.009, 'red')])
    y = -14 if front else -9
    if 'flag' in gear:
        picture, end, end_row, w, high = gear['flag']
        hand = max((rig.matrix_world @ rig.pose.bones[f'finger3-1.{s}'].head for s in 'LR'), key=lambda p: p.x)
        down = (Vector((end, y, h - end_row)) - hand).normalized()
        tube([hand - 1.5 * down + Vector((0, -0.4, 0)), (end, y, h - end_row)], 0.16, 'grey')
        cloth(prints / f'{picture}.png', end, h - end_row - 0.2, y, w, high, 0.35)
    if 'foam' in gear:  # a big hand with one finger up
        hand = max((rig.matrix_world @ rig.pose.bones[f'finger3-1.{s}'].head for s in 'LR'), key=lambda p: p.x)
        shape('ball', (hand.x + 0.3, y, hand.z + 1), (1.05, 0.5, 1.2), gear['foam'])
        shape('ball', (hand.x + 0.1, y, hand.z + 2.5), (0.42, 0.4, 1.5), gear['foam'])
        shape('ball', (hand.x - 0.7, y, hand.z + 1.5), (0.55, 0.35, 0.32), gear['foam'], turn=(0, 0.6, 0))


def person(data, prints, number, h, tilt, x, top, pose, sex, shirt, trousers, below, skin, hair, turn, front, gear):
    human, targets = service('humanservice', 'HumanService'), service('targetservice', 'TargetService')
    rng = np.random.default_rng(number)

    def of(kind, name):
        return str(next((data / kind).rglob(name)))
    macro = targets.get_default_macro_info_dict()
    macro.update(gender=float(sex == 'm'), weight=float(rng.uniform(0.45, 0.85)), muscle=0.5, age=0.75 if skin.startswith('old') else 0.6 if skin.startswith('middle') else 0.5)
    body = human.create_human(macro_detail_dict=macro)
    rig = human.add_builtin_rig(body, 'default')
    human.set_character_skin(of('skins', skin + '.mhmat'), body, skin_type='MAKESKIN')
    underneath(body, shirt, trousers, below)
    group = body.vertex_groups['body'].index  # the rest of the mesh only helps clothes to fit
    keys = body.data.shape_keys.key_blocks  # build and sex are shape keys on one common mesh
    points = [np.array([k.co for k in key.data]) for key in keys]
    grown_to = points[0] + sum((key.value * (p - points[0]) for key, p in zip(keys[1:], points[1:])), np.zeros_like(points[0]))
    skull = grown_to[[any(g.group == group for g in v.groups) for v in body.data.vertices]]
    skull = skull[skull[:, 2] > skull[:, 2].max() - 0.12]
    head = (np.ptp(skull[:, 0]) / 2, np.ptp(skull[:, 1]) / 2, (skull[:, 1].max() + skull[:, 1].min()) / 2, skull[:, 2].max())
    grown = head[3] / 1.667  # against the figure the sizes were taken from
    for kind, name, what in (('eyes', 'low-poly', 'Eyes'), ('eyebrows', 'eyebrow001', 'Eyebrows'), ('hair', hair, 'Hair'),
                             ('clothes', f'shoes0{number % 4 + 1}', 'Clothes')):
        o = human.add_mhclo_asset(of(kind, name + '.mhclo'), body, asset_type=what)
        if what == 'Hair':
            if 'cap' in gear:  # none of it comes through the cap
                b = bmesh.new()
                b.from_mesh(o.data)
                bmesh.ops.delete(b, geom=[v for v in b.verts if v.co.z > head[3] - 0.055], context='VERTS')
                b.to_mesh(o.data)
                b.free()
            dyed(o, [(0.012, 0.010, 0.010), (0.030, 0.018, 0.012), (0.06, 0.032, 0.018)][int(rng.integers(0, 3))])
    dyed(human.add_mhclo_asset(of('clothes', TROUSERS[trousers] + '.mhclo'), body), COLOURS[below])
    top_cloth = human.add_mhclo_asset(of('clothes', SHIRTS[sex][number % 2] + '.mhclo'), body)
    dyed(top_cloth, COLOURS[shirt], printed(top_cloth, prints / f'{gear["print"]}.png', grown))
    service('animationservice', 'AnimationService').import_bvh_file_as_pose(rig, of('poses', pose + '.bvh'))
    rig.rotation_euler = (math.radians(tilt), 0, math.radians(turn))  # seen a little from above: thighs show that they sit

    def box():
        bpy.context.view_layer.update()
        seen = bpy.context.evaluated_depsgraph_get()
        points = [o.evaluated_get(seen).matrix_world @ Vector(c) for o in rig.children_recursive if o.type == 'MESH'
                  for c in o.evaluated_get(seen).bound_box]
        return [min(p[i] for p in points) for i in range(3)], [max(p[i] for p in points) for i in range(3)]
    low, high = box()
    rig.scale *= (h - top - (0.03 * h if 'cap' in gear or 'ears' in gear else 0)) / (high[2] - low[2])
    low, high = box()
    rig.location += Vector((x - (low[0] + high[0]) / 2, (-6 if front else 6) - low[1], -low[2]))
    bpy.context.view_layer.update()
    worn(rig, gear, head, grown, prints, h, front)


def main():
    people, data, prints, out, *names = sys.argv[sys.argv.index('--') + 1:]
    people, data, out = json.loads(Path(people).read_text()), Path(data).resolve(), Path(out).resolve()
    prints = Path(prints).resolve()
    out.mkdir(parents=True, exist_ok=True)
    for name in names or people:
        for o in list(bpy.data.objects):
            bpy.data.objects.remove(o)
        w, h = people[name]['size']
        for n, one in enumerate(people[name]['people']):
            person(data, prints, n, h, people[name].get('tilt', 0), *one)
        for x, wide, high, colour in people[name].get('boxes', []):  # cool boxes
            shape('box', (x, -4, high * 0.4), (wide / 2, 1, high * 0.4), colour)
            shape('box', (x, -4, high * 0.88), (wide / 2 + 0.1, 1.1, high * 0.1), 'white')
        if 'banner' in people[name]:
            picture, x, row, wide, high = people[name]['banner']
            cloth(prints / f'{picture}.png', x, h - row, -16, wide, high, 0.4)
        s = bpy.context.scene
        s.render.engine = 'CYCLES'
        p = bpy.context.preferences.addons['cycles'].preferences
        p.compute_device_type = 'CUDA'
        p.get_devices()
        for d in p.devices:
            d.use = d.type == 'CUDA'
        s.cycles.device, s.cycles.samples, s.cycles.use_denoising = 'GPU', 128, True
        s.render.film_transparent, s.view_settings.view_transform = True, 'Standard'
        s.render.image_settings.color_mode = 'RGBA'
        s.render.resolution_x, s.render.resolution_y = w * people[name]['times'], h * people[name]['times']
        camera = bpy.data.objects.new('camera', bpy.data.cameras.new('camera'))
        camera.data.type, camera.data.ortho_scale, camera.data.clip_end = 'ORTHO', max(w, h), 1000
        camera.location, camera.rotation_euler = (w / 2, -200, h / 2), (math.pi / 2, 0, 0)
        s.collection.objects.link(camera)
        s.camera = camera
        lamp = bpy.data.objects.new('sun', bpy.data.lights.new('sun', 'SUN'))
        lamp.data.energy, lamp.data.angle, lamp.rotation_euler = 3.2, math.radians(3), Euler((math.radians(42), math.radians(-25), 0))
        s.collection.objects.link(lamp)
        s.world = s.world or bpy.data.worlds.new('sky')
        s.world.use_nodes = True
        s.world.node_tree.nodes['Background'].inputs[0].default_value = (0.75, 0.85, 1, 1)
        s.world.node_tree.nodes['Background'].inputs[1].default_value = 0.7
        s.render.filepath = str(out / f'{name}.png')
        bpy.ops.render.render(write_still=True)
        print('MADE', name)


if __name__ == '__main__':
    main()
