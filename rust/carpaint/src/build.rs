use std::collections::{BTreeMap, BTreeSet};

use crate::car::{CarFile, Finish, Kind, Turn as CarTurn};
use carmesh::{Fit as MeshFit, Model, Part as GlbPart};

use crate::check::{
    bounds, car_problem, check_model, mesh_fit, model_problem, number_problems, read_model, wheel_nodes,
};
use crate::picture::{embedded_texture, texture_scale, texture_transform, PictureKind, PictureSource, Pictures, UvTransform};
use crate::names::named_finish;
use crate::Problem;

const MAX_BUILD_BYTES: usize = 256 << 20;

#[derive(Debug)]
pub struct Built {
    pub files: Vec<(String, Vec<u8>)>,
    pub warnings: Vec<Problem>,
}

pub fn build_car(
    id: &str,
    car: &CarFile,
    glb: &[u8],
    lods: &[Vec<u8>],
    picture: &dyn Fn(&str) -> Option<Vec<u8>>,
) -> Result<Built, Vec<Problem>> {
    crate::car::check_id(id).map_err(|error| vec![error.at("car.toml").key("id")])?;
    if lods.len() >= gtcar::MAX_LEVELS {
        return Err(vec![car_problem("E_CAR_LOD", "A car has at most three simpler levels beside its main model.", "lods")]);
    }
    let model = read_model(glb).map_err(|problem| vec![qualify(problem, id)])?;
    let problems = check_model(car, &model, None).into_iter().map(|problem| qualify(problem, id)).collect::<Vec<_>>();
    if problems.iter().any(Problem::is_error) {
        return Err(problems);
    }
    let mut warnings = problems;
    let guessed = carmesh::guess_materials(glb)
        .map_err(|error| vec![qualify(model_problem("E_CAR_GLB", error.message, "materials"), id)])?;
    let fit = mesh_fit(car);
    let lod_models = read_lods(id, &model, lods, &fit)?;
    let mut pictures = Pictures::new(&model, picture);
    let material_info = make_materials(car, &model, &guessed, &mut pictures, &mut warnings)?;
    warnings = warnings.into_iter().map(|problem| qualify(problem, id)).collect();
    let groups = make_groups(car, &model, &fit)?;
    for group in &groups {
        let (slot, name) = match group.kind {
            gtcar::PartKind::WheelFrontLeft => ("fl", "front left"),
            gtcar::PartKind::WheelFrontRight => ("fr", "front right"),
            gtcar::PartKind::WheelRearLeft => ("rl", "rear left"),
            gtcar::PartKind::WheelRearRight => ("rr", "rear right"),
            _ => continue,
        };
        if group.off_axis > 2.0 {
            let mut note = model_problem(
                "W_CAR_WHEEL_TURN",
                format!(
                    "The {name} wheel was turned in the model. The build set it straight, because the game turns wheels about their sides."
                ),
                format!("wheels.{slot}"),
            );
            note.severity = Some("good".into());
            warnings.push(qualify(note, id));
        }
    }
    let eye = driver_eye(&groups);
    let parts = make_parts(id, &groups, &model, &lod_models, &fit, &material_info)?;
    let colours = make_colours(car)?;
    let sidecars = make_designs(id, car, &material_info, &mut pictures)?;
    let built = gtcar::Car {
        parts,
        materials: material_info.materials,
        pictures: std::mem::take(&mut pictures.pictures),
        colours,
        eye: car.eye.map(|position| gtcar::Eye { position, direction: [0.0, 0.0, 1.0] }).or(eye),
    };
    let bytes = gtcar::write(&built)
        .map_err(|error| vec![car_problem("E_CAR_BUILD", format!("The car cannot be written: {}", error.0), "car")])?;
    let mut files = Vec::new();
    let mut total = 0usize;
    push_file(&mut files, &mut total, format!("{id}.gtcar"), bytes)?;
    for (name, bytes) in sidecars {
        push_file(&mut files, &mut total, name, bytes)?;
    }
    Ok(Built { files, warnings })
}

struct MaterialInfo {
    materials: Vec<gtcar::Material>,
    transforms: Vec<UvTransform>,
    names: Vec<String>,
    default: Option<u32>,
}

struct Group {
    kind: gtcar::PartKind,
    nodes: Vec<String>,
    pivot: [f32; 3],
    turn: Option<gtcar::Turn>,
    interior: bool,
    /// A wheel's vertices are turned about its pivot so its axle lies on X; the turn is None for other parts.
    align: Option<[[f32; 3]; 3]>,
    /// How far the axle was away from X in the source model, in degrees.
    off_axis: f32,
}

fn read_lods(
    id: &str,
    base: &Model,
    lods: &[Vec<u8>],
    fit: &MeshFit,
) -> Result<Vec<Model>, Vec<Problem>> {
    let base_nodes: BTreeSet<&str> = base.parts.iter().map(|part| part.name.as_str()).collect();
    let base_materials: BTreeSet<&str> = base.materials.iter().map(|material| material.name.as_str()).collect();
    let mut models = Vec::new();
    for (index, bytes) in lods.iter().enumerate() {
        let level = index + 1;
        let model = read_model(bytes).map_err(|problem| vec![qualify_lod(problem, id, level)])?;
        let mut problems = Vec::new();
        let nodes: BTreeSet<&str> = model.parts.iter().map(|part| part.name.as_str()).collect();
        for node in base_nodes.difference(&nodes) {
            problems.push(lod_problem(id, level, "E_CAR_LOD", format!("The simpler model has no node '{node}'."), format!("parts.{node}")));
        }
        for node in nodes.difference(&base_nodes) {
            problems.push(lod_problem(id, level, "E_CAR_LOD", format!("The simpler model adds node '{node}'."), format!("parts.{node}")));
        }
        let materials: BTreeSet<&str> = model.materials.iter().map(|material| material.name.as_str()).collect();
        for name in base_materials.difference(&materials) {
            problems.push(lod_problem(id, level, "E_CAR_LOD", format!("The simpler model has no material '{name}'."), format!("materials.{name}")));
        }
        for name in materials.difference(&base_materials) {
            problems.push(lod_problem(id, level, "E_CAR_LOD", format!("The simpler model adds material '{name}'."), format!("materials.{name}")));
        }
        problems.extend(number_problems(&model).into_iter().map(|problem| qualify_lod(problem, id, level)));
        let triangles = model.triangle_count();
        if triangles > gtcar::MAX_TRIANGLES {
            problems.push(lod_problem(id, level, "E_CAR_TRIANGLES", "The simpler model has too many triangles.", "model"));
        }
        let vertices: usize = model.parts.iter().map(|part| part.positions.len()).sum();
        if vertices > gtcar::MAX_VERTICES {
            problems.push(lod_problem(id, level, "E_CAR_VERTICES", "The simpler model has too many vertices.", "model"));
        }
        let parts: Vec<&GlbPart> = model.parts.iter().collect();
        if bounds(&parts, fit).is_some_and(|(min, max)| {
            min.into_iter().chain(max).any(|value| !value.is_finite() || value.abs() > gtcar::MAX_REACH)
        }) {
            problems.push(lod_problem(id, level, "E_CAR_SIZE", "The simpler model lies outside the game's 50 m limit.", "fit"));
        }
        if !problems.is_empty() {
            return Err(problems);
        }
        models.push(model);
    }
    Ok(models)
}

fn make_materials(
    car: &CarFile,
    model: &Model,
    guessed: &BTreeMap<String, String>,
    pictures: &mut Pictures,
    warnings: &mut Vec<Problem>,
) -> Result<MaterialInfo, Vec<Problem>> {
    if model.materials.len() > gtcar::MAX_MATERIALS {
        return Err(vec![car_problem("E_CAR_MATERIAL", "The model has too many materials.", "materials")]);
    }
    let mut names = BTreeSet::new();
    for material in &model.materials {
        if !names.insert(&material.name) {
            return Err(vec![car_problem(
                "E_CAR_MATERIAL",
                format!("Material name '{}' is used more than once.", material.name),
                format!("materials.{}", material.name),
            )]);
        }
    }
    let needs_default = model.parts.iter().flat_map(|part| &part.triangles).any(|triangle| triangle.material.is_none());
    let mut materials = Vec::new();
    let mut transforms = Vec::new();
    let mut names_in_order = Vec::new();
    for (index, source) in model.materials.iter().enumerate() {
        let key = format!("materials.{}", source.name);
        let over = car.materials.get(&source.name);
        let transmission = ext_number(material_extension(source, "KHR_materials_transmission"), "transmissionFactor", 0.0).clamp(0.0, 1.0);
        let strength = ext_number(material_extension(source, "KHR_materials_emissive_strength"), "emissiveStrength", 1.0).max(0.0);
        let emissive = source.emissive.map(|channel| channel * strength);
        let base_alpha = source.base_color[3] * (1.0 - transmission);
        let kind = over
            .and_then(|material| material.kind)
            .map(finish_kind)
            .or_else(|| named_finish(&source.name).map(finish_kind))
            .or_else(|| guessed.get(&source.name).and_then(|kind| guessed_kind(kind)))
            .unwrap_or_else(|| source_kind(source));
        if let Some(clearcoat) = material_extension(source, "KHR_materials_clearcoat") {
            if kind != gtcar::MaterialKind::Paint && ext_number(Some(clearcoat), "clearcoatFactor", 0.0) > 0.0 {
                let mut note = model_problem(
                    "W_CAR_EXTENSION",
                    format!("The clear coat on '{}' only shows on paint materials, so the build left it off.", source.name),
                    &key,
                );
                note.severity = Some("good".into());
                warnings.push(note);
            }
        }
        let colour = match over.and_then(|material| material.colour.as_deref()) {
            Some(text) => linear_colour(text, &key)?,
            None => [source.base_color[0], source.base_color[1], source.base_color[2], base_alpha],
        };
        let emissive_picture = source.extra.as_ref().is_some_and(|extra| extra.get("emissiveTexture").is_some());
        if emissive_picture && kind == gtcar::MaterialKind::Light && over.and_then(|material| material.glow).is_none() {
            warnings.push(
                model_problem(
                    "W_CAR_EMISSIVE",
                    format!("The light '{0}' glows by a picture, which the game does not show, so it stays dark. Give it a glow on the material's page (`set` with the key materials.{0}.glow).", source.name),
                    &key,
                )
                .warning(),
            );
        }
        // The importer says how a surface of one of the game's cars takes the light.
        let game_light = source.extra.as_ref().map(|extra| &extra["extras"]["light"]).filter(|light| light.is_object()).map(|light| {
            ["own", "highlight", "ambient", "sharpness"].map(|key| light[key].as_f64().unwrap_or(0.0) as f32)
        });
        let glow = match over.and_then(|material| material.glow) {
            Some(glow) => {
                let strongest = emissive.into_iter().fold(0.0f32, f32::max);
                if strongest > 0.0 {
                    emissive.map(|channel| channel / strongest * glow)
                } else {
                    [glow; 3]
                }
            }
            _ if game_light.is_some() => [0, 1, 2].map(|i| game_light.unwrap_or_default()[i]),
            None if kind == gtcar::MaterialKind::Light && !emissive_picture => emissive,
            None => [0.0; 3],
        };
        let mut transform = UvTransform::default();
        let mut transform_label: Option<&str> = None;
        for (picture_kind, label) in [(PictureKind::Colour, "colour"), (PictureKind::Normal(1000), "normal"), (PictureKind::Surface, "surface")] {
            let Some(found) = one(texture_transform(model, index, picture_kind))? else {
                continue;
            };
            if found.tex_coord != 0 {
                warnings.push(
                    model_problem(
                        "W_CAR_TEXTURE_TRANSFORM",
                        format!("A picture on the material '{}' uses the second layout of the model, which the game does not have, so it may sit wrong. Give the material its picture in the first layout in your 3D program.", source.name),
                        &key,
                    )
                    .warning(),
                );
                continue;
            }
            if found.is_identity() {
                continue;
            }
            if transform_label.is_none() {
                transform = found;
                transform_label = Some(label);
            } else if found != transform {
                warnings.push(
                    model_problem(
                        "W_CAR_TEXTURE_TRANSFORM",
                        format!(
                            "The pictures on the material '{}' are moved differently; the game moves all of them as the {} picture. Place them alike in your 3D program if it looks wrong.",
                            source.name,
                            transform_label.unwrap_or(label)
                        ),
                        &key,
                    )
                    .warning(),
                );
            }
        }
        let strength = texture_scale(model, index, PictureKind::Normal(1000)).unwrap_or(1.0).clamp(0.0, 10.0);
        let normals = PictureKind::Normal((strength * 1000.0).round() as u32);
        let colour_picture = match over.and_then(|material| material.picture.as_deref()) {
            Some(name) => Some(one(pictures.base(PictureSource::External(name.into()), PictureKind::Colour, &key))?),
            None => match one(embedded_texture(model, index, PictureKind::Colour, &key))? {
                Some(picture) => {
                    // The game lays the picture over the paint by its alpha.
                    let covers = kind == gtcar::MaterialKind::Paint && alpha_mode(source).is_none_or(|mode| mode == "OPAQUE");
                    Some(one(pictures.base(picture, if covers { PictureKind::Solid } else { PictureKind::Colour }, &key))?)
                }
                None => None,
            },
        };
        let normal_picture = if strength == 0.0 {
            None
        } else {
            match one(embedded_texture(model, index, normals, &key))? {
                Some(source) => Some(one(pictures.base(source, normals, &key))?),
                None => None,
            }
        };
        let surface_picture = match one(embedded_texture(model, index, PictureKind::Surface, &key))? {
            Some(source) => Some(one(pictures.base(source, PictureKind::Surface, &key))?),
            None => None,
        };
        // Only glass is drawn half through; what else is see-through is cut out at the middle.
        let cut_out = match kind {
            gtcar::MaterialKind::Glass => false,
            // On paint a picture that is half through lies over the colour.
            gtcar::MaterialKind::Paint => alpha_mode(source) == Some("MASK"),
            _ => matches!(alpha_mode(source), Some("MASK" | "BLEND")),
        };
        materials.push(gtcar::Material {
            kind,
            colour,
            glow,
            roughness: match game_light {
                Some([.., sharpness]) => 1.0 / sharpness.max(1.0),
                None => over.and_then(|material| material.rough).unwrap_or(source.roughness),
            },
            metal: over.and_then(|material| material.metal).unwrap_or(source.metallic),
            colour_picture,
            normal_picture,
            surface_picture,
            two_sided: source.double_sided,
            cut_out,
            game_light: game_light.is_some(),
        });
        transforms.push(transform);
        names_in_order.push(source.name.clone());
    }
    for extension in extension_names(model) {
        match extension.as_str() {
            "KHR_texture_transform" | "KHR_materials_transmission" | "KHR_materials_emissive_strength" | "KHR_materials_clearcoat" => {}
            "KHR_materials_iridescence" => warnings.push(
                model_problem(
                    "W_CAR_EXTENSION",
                    "The model has paint that changes its colour with the angle. In the game a colour does that with Pearl on the car's page (`set` with the key colours.0.pearl).",
                    "extensions",
                )
                .warning(),
            ),
            "KHR_materials_variants" => warnings.push(
                model_problem(
                    "W_CAR_EXTENSION",
                    "The model brings several versions of its materials; the game uses the first. Add the other colours on the car's page (`add_colour`).",
                    "extensions",
                )
                .warning(),
            ),
            other => warnings.push(
                model_problem("W_CAR_EXTENSION", format!("The model uses '{other}', which the game does not have. It is left out; there is nothing to do if the car looks right."), "extensions").warning(),
            ),
        }
    }
    let default = if needs_default {
        if let Some(index) = names_in_order.iter().position(|name| name.is_empty()) {
            Some(index as u32)
        } else {
            let index = materials.len() as u32;
            materials.push(gtcar::Material {
                kind: gtcar::MaterialKind::Plastic,
                colour: [0.5, 0.5, 0.5, 1.0],
                glow: [0.0; 3],
                roughness: 0.8,
                metal: 0.0,
                colour_picture: None,
                normal_picture: None,
                surface_picture: None,
                two_sided: false,
                cut_out: false,
                game_light: false,
            });
            transforms.push(UvTransform::default());
            names_in_order.push(String::new());
            Some(index)
        }
    } else {
        None
    };
    Ok(MaterialInfo { materials, transforms, names: names_in_order, default })
}

fn alpha_mode(material: &carmesh::Material) -> Option<&str> {
    material.extra.as_ref()?.get("alphaMode")?.as_str()
}

fn make_groups(car: &CarFile, model: &Model, fit: &MeshFit) -> Result<Vec<Group>, Vec<Problem>> {
    let wheels = wheel_nodes(&car.wheels);
    let mut groups = Vec::new();
    let body: Vec<String> = model
        .parts
        .iter()
        .filter(|part| {
            !wheels.contains(&part.name) && matches!(car.parts.get(&part.name), None | Some(Kind::Body))
        })
        .map(|part| part.name.clone())
        .collect();
    groups.push(Group {
        kind: gtcar::PartKind::Body,
        nodes: body,
        pivot: [0.0; 3],
        turn: None,
        interior: false,
        align: None,
        off_axis: 0.0,
    });
    for (slot, kind) in [
        ("fl", gtcar::PartKind::WheelFrontLeft),
        ("fr", gtcar::PartKind::WheelFrontRight),
        ("rl", gtcar::PartKind::WheelRearLeft),
        ("rr", gtcar::PartKind::WheelRearRight),
    ] {
        let wheel = car
            .wheels
            .each()
            .into_iter()
            .find(|(name, _)| *name == slot)
            .and_then(|(_, wheel)| wheel)
            .ok_or_else(|| vec![car_problem("E_CAR_WHEELS", format!("Mark the {slot} wheel."), format!("wheels.{slot}"))])?;
        let (align, off_axis) = wheel_alignment(model, &wheel.parts, fit, wheel.centre);
        groups.push(Group {
            kind,
            nodes: wheel.parts.clone(),
            pivot: wheel.centre,
            turn: None,
            interior: false,
            align,
            off_axis,
        });
    }
    for role in [
        Kind::Glass,
        Kind::HeadLight,
        Kind::TailLight,
        Kind::BrakeLight,
        Kind::ReverseLight,
        Kind::Indicator,
        Kind::Plate,
        Kind::Interior,
        Kind::SteeringWheel,
        Kind::NeedleSpeed,
        Kind::NeedleRpm,
    ] {
        let nodes: Vec<String> = model
            .parts
            .iter()
            .filter(|part| car.parts.get(&part.name) == Some(&role))
            .map(|part| part.name.clone())
            .collect();
        if nodes.is_empty() {
            continue;
        }
        let turning = matches!(role, Kind::SteeringWheel | Kind::NeedleSpeed | Kind::NeedleRpm);
        let turn = nodes.iter().find_map(|node| car.turns.get(node));
        let centre = group_centre(model, &nodes, fit)?;
        let pivot = turn.and_then(|turn| turn.pivot).unwrap_or(centre);
        let turn = if turning {
            let turn = turn.ok_or_else(|| vec![car_problem("E_CAR_TURN", "Mark the axis and range of this part.", "turns")])?;
            Some(convert_turn(turn)?)
        } else {
            None
        };
        groups.push(Group {
            kind: part_kind(role),
            nodes,
            pivot,
            turn,
            interior: matches!(role, Kind::Interior | Kind::SteeringWheel | Kind::NeedleSpeed | Kind::NeedleRpm),
            align: None,
            off_axis: 0.0,
        });
    }
    Ok(groups)
}

fn make_parts(
    id: &str,
    groups: &[Group],
    base: &Model,
    lods: &[Model],
    fit: &MeshFit,
    materials: &MaterialInfo,
) -> Result<Vec<gtcar::Part>, Vec<Problem>> {
    let mut parts = Vec::new();
    for group in groups {
        let mut levels = vec![meshes_for_model(id, group, base, None, fit, materials)?];
        if !group.interior {
            for (index, model) in lods.iter().enumerate() {
                levels.push(meshes_for_model(id, group, model, Some(index + 1), fit, materials)?);
            }
        }
        parts.push(gtcar::Part { kind: group.kind, pivot: group.pivot, turn: group.turn, levels });
    }
    Ok(parts)
}

fn meshes_for_model(
    id: &str,
    group: &Group,
    model: &Model,
    lod: Option<usize>,
    fit: &MeshFit,
    materials: &MaterialInfo,
) -> Result<Vec<gtcar::Mesh>, Vec<Problem>> {
    let mut indices = BTreeMap::new();
    for (index, material) in model.materials.iter().enumerate() {
        let Some(target) = materials.names.iter().position(|name| name == &material.name) else {
            let problem = match lod {
                Some(level) => lod_problem(
                    id,
                    level,
                    "E_CAR_LOD",
                    format!("The simpler model has unknown material '{}'.", material.name),
                    format!("materials.{}", material.name),
                ),
                None => car_problem(
                    "E_CAR_MATERIAL",
                    format!("Unknown material '{}'.", material.name),
                    format!("materials.{}", material.name),
                ),
            };
            return Err(vec![problem]);
        };
        indices.insert(index as u32, target as u32);
    }
    let mut meshes: BTreeMap<u32, gtcar::Mesh> = BTreeMap::new();
    for node in &group.nodes {
        let Some(part) = model.parts.iter().find(|part| &part.name == node) else {
            return Err(vec![match lod {
                Some(level) => lod_problem(id, level, "E_CAR_LOD", format!("The simpler model has no node '{node}'."), format!("parts.{node}")),
                None => car_problem("E_CAR_NODE", format!("The GLB has no node '{node}'."), format!("parts.{node}")),
            }]);
        };
        append_part(&mut meshes, part, group.pivot, group.align, fit, &indices, materials.default, &materials.transforms, lod, id)?;
    }
    Ok(meshes.into_values().collect())
}

fn append_part(
    meshes: &mut BTreeMap<u32, gtcar::Mesh>,
    part: &GlbPart,
    pivot: [f32; 3],
    align: Option<[[f32; 3]; 3]>,
    fit: &MeshFit,
    materials: &BTreeMap<u32, u32>,
    default: Option<u32>,
    transforms: &[UvTransform],
    lod: Option<usize>,
    id: &str,
) -> Result<(), Vec<Problem>> {
    let mut remaps: BTreeMap<u32, BTreeMap<u32, u32>> = BTreeMap::new();
    for triangle in &part.triangles {
        let material = match triangle.material {
            Some(index) => *materials.get(&index).ok_or_else(|| {
                vec![car_problem("E_CAR_MATERIAL", format!("Node '{}' has an unknown material.", part.name), format!("parts.{}", part.name))]
            })?,
            None => default.ok_or_else(|| {
                vec![car_problem("E_CAR_MATERIAL", format!("Node '{}' has triangles without a material.", part.name), format!("parts.{}", part.name))]
            })?,
        };
        let transform = transforms.get(material as usize).copied().unwrap_or_default();
        for corner in triangle.v {
            let mesh = meshes.entry(material).or_insert_with(|| gtcar::Mesh { material, ..gtcar::Mesh::default() });
            let remap = remaps.entry(material).or_default();
            if let Some(index) = remap.get(&corner) {
                mesh.indices.push(*index);
                continue;
            }
            let index = mesh.vertices.len() as u32;
            let vertex = make_vertex(part, corner, pivot, align, fit, transform).map_err(|problem| {
                vec![match lod {
                    Some(level) => qualify_lod(problem, id, level),
                    None => problem,
                }]
            })?;
            mesh.vertices.push(vertex);
            mesh.indices.push(index);
            remap.insert(corner, index);
        }
    }
    Ok(())
}

fn make_vertex(
    part: &GlbPart,
    index: u32,
    pivot: [f32; 3],
    align: Option<[[f32; 3]; 3]>,
    fit: &MeshFit,
    transform: UvTransform,
) -> Result<gtcar::Vertex, Problem> {
    let position = part.positions.get(index as usize).ok_or_else(|| {
        model_problem("E_CAR_INDEX", format!("Node '{}' has a triangle outside its vertices.", part.name), format!("parts.{}", part.name))
    })?;
    let mut position = fit.apply_point(*position);
    for axis in 0..3 {
        position[axis] -= pivot[axis];
    }
    if let Some(align) = align {
        position = align_vector(align, position);
    }
    let mut normal = part.normals.get(index as usize).map(|normal| unit(fit_vector(fit, *normal))).unwrap_or([0.0; 3]);
    if let Some(align) = align {
        normal = unit(align_vector(align, normal));
    }
    let uv = transform.apply(part.uvs.get(index as usize).copied().unwrap_or([0.0; 2]));
    Ok(gtcar::Vertex { position, normal, tangent: [0.0; 4], uv })
}

fn make_colours(car: &CarFile) -> Result<Vec<gtcar::Colour>, Vec<Problem>> {
    if car.colours.is_empty() {
        return Err(vec![car_problem("E_CAR_COLOURS", "Mark at least one colour for this car.", "colours")]);
    }
    car.colours
        .iter()
        .enumerate()
        .map(|(index, colour)| {
            let key = format!("colours.{index}");
            let paint = linear_colour(&colour.colour, &key)?;
            let pearl = match &colour.pearl_colour {
                Some(text) => linear_colour(text, &format!("{key}.pearl_colour"))?,
                None => [0.0; 4],
            };
            Ok(gtcar::Colour {
                name: colour.name.clone(),
                paint: [paint[0], paint[1], paint[2]],
                metallic: colour.metallic,
                pearl: [pearl[0], pearl[1], pearl[2]],
                pearl_strength: colour.pearl,
                design: !colour.design.is_empty(),
            })
        })
        .collect()
}

fn make_designs(
    id: &str,
    car: &CarFile,
    materials: &MaterialInfo,
    pictures: &mut Pictures,
) -> Result<Vec<(String, Vec<u8>)>, Vec<Problem>> {
    let mut files = Vec::new();
    for (index, colour) in car.colours.iter().enumerate() {
        if colour.design.is_empty() {
            continue;
        }
        let mut design = gtcar::PaintDesign::default();
        for (name, file) in &colour.design {
            let key = format!("colours.{index}.design.{name}");
            let material = materials.names.iter().position(|candidate| candidate == name).ok_or_else(|| {
                vec![car_problem("E_CAR_MATERIAL", format!("The GLB has no material '{name}'."), &key)]
            })? as u32;
            if materials.materials[material as usize].kind != gtcar::MaterialKind::Paint {
                return Err(vec![car_problem("E_CAR_DESIGN", format!("Paint designs need a paint material; '{name}' is not paint."), &key)]);
            }
            let picture = one(pictures.design(PictureSource::External(file.clone()), PictureKind::Colour, &key))?;
            design.pictures.push((material, picture));
        }
        design.pictures.sort_by_key(|(material, _)| *material);
        if design.pictures.len() > gtcar::MAX_PICTURES {
            return Err(vec![car_problem("E_CAR_PICTURE_SIZE", "One paint design has too many pictures.", format!("colours.{index}.design"))]);
        }
        let bytes = gtcar::write_design(&design)
            .map_err(|error| vec![car_problem("E_CAR_BUILD", format!("The paint design cannot be written: {}", error.0), format!("colours.{index}.design"))])?;
        files.push((gtcar::design_file(&format!("{id}.gtcar"), index), bytes));
    }
    Ok(files)
}

fn driver_eye(groups: &[Group]) -> Option<gtcar::Eye> {
    let steering = groups.iter().find(|group| group.kind == gtcar::PartKind::SteeringWheel)?;
    let pivot = steering.pivot;
    Some(gtcar::Eye {
        position: [pivot[0], pivot[1] + 0.15, pivot[2] - 0.35],
        direction: [0.0, 0.0, 1.0],
    })
}

fn material_extension<'a>(material: &'a carmesh::Material, name: &str) -> Option<&'a serde_json::Value> {
    material.extra.as_ref()?.get("extensions")?.get(name)
}

fn ext_number(extension: Option<&serde_json::Value>, key: &str, default: f32) -> f32 {
    extension
        .and_then(|value| value.get(key))
        .and_then(serde_json::Value::as_f64)
        .filter(|number| number.is_finite())
        .and_then(|number| {
            let number = number as f32;
            number.is_finite().then_some(number)
        })
        .unwrap_or(default)
}

fn extension_names(model: &Model) -> BTreeSet<String> {
    let mut names = BTreeSet::new();
    if let Some(list) = model.glb.root.get("extensionsUsed").and_then(serde_json::Value::as_array) {
        names.extend(list.iter().filter_map(serde_json::Value::as_str).map(str::to_owned));
    }
    if let Some(list) = model.glb.root.get("extensionsRequired").and_then(serde_json::Value::as_array) {
        names.extend(list.iter().filter_map(serde_json::Value::as_str).map(str::to_owned));
    }
    if let Some(object) = model.glb.root.get("extensions").and_then(serde_json::Value::as_object) {
        names.extend(object.keys().cloned());
    }
    for material in &model.materials {
        let Some(extra) = material.extra.as_ref() else {
            continue;
        };
        if let Some(object) = extra.get("extensions").and_then(serde_json::Value::as_object) {
            names.extend(object.keys().cloned());
        }
        for texture in texture_objects(extra) {
            if let Some(object) = texture.get("extensions").and_then(serde_json::Value::as_object) {
                names.extend(object.keys().cloned());
            }
        }
    }
    names
}

fn texture_objects(extra: &serde_json::Value) -> Vec<&serde_json::Value> {
    let mut out = Vec::new();
    if let Some(value) = extra.get("pbrMetallicRoughness") {
        for key in ["baseColorTexture", "metallicRoughnessTexture"] {
            if let Some(texture) = value.get(key) {
                out.push(texture);
            }
        }
    }
    for key in ["normalTexture", "occlusionTexture", "emissiveTexture"] {
        if let Some(texture) = extra.get(key) {
            out.push(texture);
        }
    }
    out
}

fn group_centre(model: &Model, nodes: &[String], fit: &MeshFit) -> Result<[f32; 3], Vec<Problem>> {
    let parts: Vec<&GlbPart> = nodes.iter().filter_map(|node| model.parts.iter().find(|part| &part.name == node)).collect();
    let (min, max) = bounds(&parts, fit)
        .ok_or_else(|| vec![model_problem("E_CAR_VERTEX", "A part has no finite vertices for its pivot.", "parts")])?;
    Ok(std::array::from_fn(|axis| (min[axis] + max[axis]) * 0.5))
}

fn convert_turn(turn: &CarTurn) -> Result<gtcar::Turn, Vec<Problem>> {
    Ok(gtcar::Turn {
        axis: unit(turn.axis),
        angles: turn.angles.map(f32::to_radians),
        values: turn.values,
    })
}

/// Finds a wheel's axle as the thinnest direction of its vertices and the turn about its pivot that puts it on X.
fn wheel_alignment(model: &Model, nodes: &[String], fit: &MeshFit, pivot: [f32; 3]) -> (Option<[[f32; 3]; 3]>, f32) {
    let mut sum = [0.0f64; 3];
    let mut square = [[0.0f64; 3]; 3];
    let mut count = 0u64;
    for part in model.parts.iter().filter(|part| nodes.contains(&part.name)) {
        for position in &part.positions {
            if !position.iter().all(|value| value.is_finite()) {
                continue;
            }
            let fitted = fit.apply_point(*position);
            if !fitted.iter().all(|value| value.is_finite()) {
                continue;
            }
            let offset: [f64; 3] = std::array::from_fn(|axis| f64::from(fitted[axis]) - f64::from(pivot[axis]));
            count += 1;
            for axis in 0..3 {
                sum[axis] += offset[axis];
                for other in 0..3 {
                    square[axis][other] += offset[axis] * offset[other];
                }
            }
        }
    }
    if count < 4 {
        return (None, 0.0);
    }
    let n = count as f64;
    let mut covariance = [[0.0f64; 3]; 3];
    for axis in 0..3 {
        for other in 0..3 {
            covariance[axis][other] = square[axis][other] / n - (sum[axis] / n) * (sum[other] / n);
        }
    }
    let mut axis = match smallest_eigenvector(covariance) {
        Some(axis) if axis.iter().all(|value| value.is_finite()) => axis,
        _ => return (None, 0.0),
    };
    let length = axis.iter().map(|value| value * value).sum::<f64>().sqrt();
    if length < 1e-12 {
        return (None, 0.0);
    }
    for value in &mut axis {
        *value /= length;
    }
    if axis[0] < 0.0 || (axis[0] == 0.0 && axis[2] < 0.0) {
        axis = axis.map(|value| -value);
    }
    let off_axis = libm::acos(axis[0].clamp(-1.0, 1.0)).to_degrees() as f32;
    let target = [1.0f64, 0.0, 0.0];
    let cross = [axis[1] * target[2] - axis[2] * target[1], axis[2] * target[0] - axis[0] * target[2], axis[0] * target[1] - axis[1] * target[0]];
    let sin = cross.iter().map(|value| value * value).sum::<f64>().sqrt();
    if sin < 1e-9 {
        return (None, off_axis);
    }
    let cos = axis[0];
    let k = cross.map(|value| value / sin);
    let kk = [
        [k[0] * k[0], k[0] * k[1], k[0] * k[2]],
        [k[1] * k[0], k[1] * k[1], k[1] * k[2]],
        [k[2] * k[0], k[2] * k[1], k[2] * k[2]],
    ];
    let skew = [[0.0, -k[2], k[1]], [k[2], 0.0, -k[0]], [-k[1], k[0], 0.0]];
    let one_minus = 1.0 - cos;
    let mut align = [[0.0f32; 3]; 3];
    for row in 0..3 {
        for column in 0..3 {
            let identity = if row == column { cos } else { 0.0 };
            align[row][column] = (identity + sin * skew[row][column] + one_minus * kk[row][column]) as f32;
        }
    }
    (Some(align), off_axis)
}

fn align_vector(matrix: [[f32; 3]; 3], vector: [f32; 3]) -> [f32; 3] {
    std::array::from_fn(|row| matrix[row][0] * vector[0] + matrix[row][1] * vector[1] + matrix[row][2] * vector[2])
}

/// The eigenvector of the smallest eigenvalue of a symmetric 3 x 3 matrix, by Jacobi rotations.
fn smallest_eigenvector(mut matrix: [[f64; 3]; 3]) -> Option<[f64; 3]> {
    let mut vectors = [[1.0, 0.0, 0.0], [0.0, 1.0, 0.0], [0.0, 0.0, 1.0]];
    for _ in 0..32 {
        let mut p = 0;
        let mut q = 1;
        let mut largest = matrix[0][1].abs();
        for (i, j) in [(0usize, 2usize), (1, 2)] {
            if matrix[i][j].abs() > largest {
                largest = matrix[i][j].abs();
                p = i;
                q = j;
            }
        }
        if largest < 1e-14 {
            break;
        }
        let angle = 0.5 * libm::atan2(2.0 * matrix[p][q], matrix[q][q] - matrix[p][p]);
        let (sin, cos) = libm::sincos(angle);
        let (app, aqq, apq) = (matrix[p][p], matrix[q][q], matrix[p][q]);
        matrix[p][p] = cos * cos * app - 2.0 * sin * cos * apq + sin * sin * aqq;
        matrix[q][q] = sin * sin * app + 2.0 * sin * cos * apq + cos * cos * aqq;
        matrix[p][q] = 0.0;
        matrix[q][p] = 0.0;
        for other in 0..3 {
            if other == p || other == q {
                continue;
            }
            let (arp, arq) = (matrix[other][p], matrix[other][q]);
            matrix[other][p] = cos * arp - sin * arq;
            matrix[p][other] = matrix[other][p];
            matrix[other][q] = sin * arp + cos * arq;
            matrix[q][other] = matrix[other][q];
        }
        for row in 0..3 {
            let (vip, viq) = (vectors[row][p], vectors[row][q]);
            vectors[row][p] = cos * vip - sin * viq;
            vectors[row][q] = sin * vip + cos * viq;
        }
    }
    let mut smallest = 0;
    for index in 1..3 {
        if matrix[index][index] < matrix[smallest][smallest] {
            smallest = index;
        }
    }
    let axis = [vectors[0][smallest], vectors[1][smallest], vectors[2][smallest]];
    axis.iter().all(|value| value.is_finite()).then_some(axis)
}

fn fit_vector(fit: &MeshFit, vector: [f32; 3]) -> [f32; 3] {
    let origin = fit.apply_point([0.0; 3]);
    let point = fit.apply_point(vector);
    std::array::from_fn(|axis| point[axis] - origin[axis])
}

fn unit(vector: [f32; 3]) -> [f32; 3] {
    let length = vector.iter().map(|value| value * value).sum::<f32>().sqrt();
    if length > 1e-20 { vector.map(|value| value / length) } else { [0.0; 3] }
}

pub(crate) fn linear_colour(text: &str, key: &str) -> Result<[f32; 4], Vec<Problem>> {
    let rgba = crate::car::colour(text)
        .ok_or_else(|| vec![car_problem("E_CAR_COLOUR", format!("'{text}' is not #rrggbb or #rrggbbaa."), key)])?;
    let mut linear = [0.0; 4];
    for axis in 0..3 {
        let value = f32::from(rgba[axis]) / 255.0;
        linear[axis] = if value <= 0.04045 { value / 12.92 } else { libm::powf((value + 0.055) / 1.055, 2.4) };
    }
    linear[3] = f32::from(rgba[3]) / 255.0;
    Ok(linear)
}

fn finish_kind(kind: Finish) -> gtcar::MaterialKind {
    match kind {
        Finish::Paint => gtcar::MaterialKind::Paint,
        Finish::Metal => gtcar::MaterialKind::Metal,
        Finish::Chrome => gtcar::MaterialKind::Chrome,
        Finish::Glass => gtcar::MaterialKind::Glass,
        Finish::Rubber => gtcar::MaterialKind::Rubber,
        Finish::Plastic => gtcar::MaterialKind::Plastic,
        Finish::Light => gtcar::MaterialKind::Light,
    }
}

fn guessed_kind(kind: &str) -> Option<gtcar::MaterialKind> {
    Some(match kind {
        "paint" => gtcar::MaterialKind::Paint,
        "metal" => gtcar::MaterialKind::Metal,
        "chrome" => gtcar::MaterialKind::Chrome,
        "glass" => gtcar::MaterialKind::Glass,
        "rubber" => gtcar::MaterialKind::Rubber,
        "plastic" => gtcar::MaterialKind::Plastic,
        "light" => gtcar::MaterialKind::Light,
        _ => return None,
    })
}

fn source_kind(material: &carmesh::Material) -> gtcar::MaterialKind {
    if material.base_color[3] < 0.95 {
        gtcar::MaterialKind::Glass
    } else if material_extension(material, "KHR_materials_emissive_strength").is_some()
        && material.emissive.iter().any(|channel| *channel > 0.02)
    {
        gtcar::MaterialKind::Light
    } else if material.metallic > 0.8 && material.roughness < 0.25 {
        gtcar::MaterialKind::Chrome
    } else if material.metallic >= 0.5 {
        gtcar::MaterialKind::Metal
    } else if material.roughness >= 0.75 && material.base_color[..3].iter().sum::<f32>() < 0.36 {
        gtcar::MaterialKind::Rubber
    } else if material.metallic < 0.3 && material.roughness >= 0.45 {
        gtcar::MaterialKind::Plastic
    } else {
        gtcar::MaterialKind::Paint
    }
}

fn part_kind(kind: Kind) -> gtcar::PartKind {
    match kind {
        Kind::Body => gtcar::PartKind::Body,
        Kind::Wheel => gtcar::PartKind::Body,
        Kind::Glass => gtcar::PartKind::Glass,
        Kind::HeadLight => gtcar::PartKind::HeadLight,
        Kind::TailLight => gtcar::PartKind::TailLight,
        Kind::BrakeLight => gtcar::PartKind::BrakeLight,
        Kind::ReverseLight => gtcar::PartKind::ReverseLight,
        Kind::Indicator => gtcar::PartKind::Indicator,
        Kind::Plate => gtcar::PartKind::NumberPlate,
        Kind::Interior => gtcar::PartKind::Interior,
        Kind::SteeringWheel => gtcar::PartKind::SteeringWheel,
        Kind::NeedleSpeed => gtcar::PartKind::SpeedNeedle,
        Kind::NeedleRpm => gtcar::PartKind::EngineSpeedNeedle,
        Kind::Hidden => gtcar::PartKind::Body,
    }
}

fn one<T>(result: Result<T, Problem>) -> Result<T, Vec<Problem>> {
    result.map_err(|problem| vec![problem])
}

fn push_file(files: &mut Vec<(String, Vec<u8>)>, total: &mut usize, name: String, bytes: Vec<u8>) -> Result<(), Vec<Problem>> {
    *total = total.checked_add(bytes.len()).ok_or_else(|| vec![car_problem("E_CAR_BUILD_SIZE", "The car's files are too large together.", "car")])?;
    if *total > MAX_BUILD_BYTES {
        return Err(vec![car_problem("E_CAR_BUILD_SIZE", "The car's files are larger than 256 MiB together.", "car")]);
    }
    files.push((name, bytes));
    Ok(())
}

fn qualify(mut problem: Problem, id: &str) -> Problem {
    match problem.file.as_deref() {
        Some("car.toml") => problem.file = Some(format!("cars/{id}/car.toml")),
        Some("model.glb") => problem.file = Some(format!("cars/{id}/model.glb")),
        _ => {}
    }
    problem
}

fn qualify_lod(mut problem: Problem, id: &str, level: usize) -> Problem {
    if problem.file.as_deref() == Some("model.glb") {
        problem.file = Some(format!("cars/{id}/model.lod{level}.glb"));
    } else {
        problem = qualify(problem, id);
    }
    problem
}

fn lod_problem(id: &str, level: usize, code: &str, message: impl Into<String>, key: impl Into<String>) -> Problem {
    Problem::new(code, message).at(format!("cars/{id}/model.lod{level}.glb")).key(key)
}
