use std::collections::{BTreeMap, BTreeSet};

use crate::car::{CarFile, Kind, Wheels};
use carmesh::{Fit as MeshFit, Model, Part};

use crate::Problem;

pub(crate) const MAX_GLB_BYTES: usize = 256 << 20;
pub(crate) const WARN_TRIANGLES: usize = 250_000;

pub fn check(car: &CarFile, glb: &[u8], like_wheelbase: Option<f32>) -> Vec<Problem> {
    let model = match read_model(glb) {
        Ok(model) => model,
        Err(problem) => return vec![problem],
    };
    check_model(car, &model, like_wheelbase)
}

pub(crate) fn check_model(car: &CarFile, model: &Model, like_wheelbase: Option<f32>) -> Vec<Problem> {
    let mut problems = reference_problems(car, model);
    problems.extend(number_problems(model));
    let fit = mesh_fit(car);
    let visible: Vec<&Part> = model
        .parts
        .iter()
        .filter(|part| car.parts.get(&part.name) != Some(&Kind::Hidden))
        .collect();
    if let Some((min, max)) = bounds(&visible, &fit) {
        let size: [f32; 3] = std::array::from_fn(|axis| max[axis] - min[axis]);
        let largest = size.into_iter().fold(0.0f32, f32::max);
        if min.into_iter().chain(max).any(|value| value.abs() > gtcar::MAX_REACH) {
            problems.push(model_problem(
                "E_CAR_SIZE",
                format!("The car is too large; no point may be more than {} m from its origin.", gtcar::MAX_REACH),
                "fit",
            ));
        } else if largest < 1.0 {
            problems.push(model_problem("E_CAR_SIZE", "The car is less than 1 m long. Give its real length under Size and place (`set_up_car` with length).", "fit").warning());
        } else if largest > 20.0 {
            problems.push(model_problem("E_CAR_SIZE", "The car is more than 20 m long. Give its real length under Size and place (`set_up_car` with length).", "fit").warning());
        }
    } else {
        problems.push(model_problem("E_CAR_SIZE", "The model has no shape that can be measured.", "fit"));
    }
    let triangles = model.triangle_count();
    if triangles == 0 {
        problems.push(model_problem("E_CAR_TRIANGLES", "The model has no triangles.", "model"));
    } else if triangles > gtcar::MAX_TRIANGLES {
        problems.push(model_problem(
            "E_CAR_TRIANGLES",
            format!("The model has {triangles} triangles; at most {} are allowed.", gtcar::MAX_TRIANGLES),
            "model",
        ));
    } else if triangles > WARN_TRIANGLES {
        problems.push(model_problem(
            "E_CAR_TRIANGLES",
            format!("The model has {triangles} triangles and may be slow to draw. `simplify_model` makes it lighter."),
            "model",
        ).warning());
    }
    let vertices: usize = model.parts.iter().map(|part| part.positions.len()).sum();
    if vertices > gtcar::MAX_VERTICES {
        problems.push(model_problem(
            "E_CAR_VERTICES",
            format!("The model has {vertices} points; at most {} are allowed.", gtcar::MAX_VERTICES),
            "model",
        ));
    }
    problems.extend(like_wheelbase.and_then(|metres| wheelbase_warning(car, metres)));
    problems
}

pub(crate) fn read_model(glb: &[u8]) -> Result<Model, Problem> {
    if glb.len() > MAX_GLB_BYTES {
        return Err(model_problem("E_CAR_GLB", "The model file is larger than 256 MB.", "model"));
    }
    carmesh::read_glb(glb).map_err(|error| {
        model_problem("E_CAR_GLB", format!("The model cannot be read: {} {}.", error.code, error.message), "model")
    })
}

pub(crate) fn mesh_fit(car: &CarFile) -> MeshFit {
    MeshFit { scale: car.fit.scale, turn: car.fit.turn, r#move: car.fit.shift }
}

pub(crate) fn wheel_nodes(wheels: &Wheels) -> BTreeSet<String> {
    wheels
        .each()
        .into_iter()
        .filter_map(|(_, wheel)| wheel)
        .flat_map(|wheel| wheel.parts.iter().cloned())
        .collect()
}

/// A car drives with the wheelbase of `like`, whose length in metres is given: more than a tenth between the two shows.
pub fn wheelbase_warning(car: &CarFile, like: f32) -> Option<Problem> {
    let own = wheelbase(&car.wheels).filter(|own| like > 0.0 && (own - like).abs() > like * 0.1)?;
    let text = format!(
        "Front and rear wheels stand {own:.2} m apart, those of {} {like:.2} m. The car drives with the second. Choose a car nearer to yours in size under Drives like (`set` with the key car.like), or leave it.",
        car.car.like
    );
    Some(car_problem("W_CAR_WHEELBASE", text, "wheels").warning())
}

pub(crate) fn wheelbase(wheels: &Wheels) -> Option<f32> {
    let front = (wheels.fl.as_ref()?.centre[2] + wheels.fr.as_ref()?.centre[2]) * 0.5;
    let rear = (wheels.rl.as_ref()?.centre[2] + wheels.rr.as_ref()?.centre[2]) * 0.5;
    Some((front - rear).abs())
}

pub(crate) fn bounds(parts: &[&Part], fit: &MeshFit) -> Option<([f32; 3], [f32; 3])> {
    let mut min = [f32::INFINITY; 3];
    let mut max = [f32::NEG_INFINITY; 3];
    let mut any = false;
    for position in parts.iter().flat_map(|part| part.positions.iter()) {
        if !position.iter().all(|value| value.is_finite()) {
            continue;
        }
        let position = fit.apply_point(*position);
        if !position.iter().all(|value| value.is_finite()) {
            continue;
        }
        any = true;
        for axis in 0..3 {
            min[axis] = min[axis].min(position[axis]);
            max[axis] = max[axis].max(position[axis]);
        }
    }
    any.then_some((min, max))
}

fn place(slot: &str) -> &'static str {
    match slot {
        "fl" => "front left",
        "fr" => "front right",
        "rl" => "rear left",
        _ => "rear right",
    }
}

fn turning(kind: Kind) -> &'static str {
    match kind {
        Kind::NeedleSpeed => "needle of the speed",
        Kind::NeedleRpm => "needle of the engine speed",
        _ => "steering wheel",
    }
}

pub(crate) fn reference_problems(car: &CarFile, model: &Model) -> Vec<Problem> {
    let mut problems = Vec::new();
    let nodes: BTreeSet<&str> = model.parts.iter().map(|part| part.name.as_str()).collect();
    let materials: BTreeSet<&str> = model.materials.iter().map(|material| material.name.as_str()).collect();
    let wheels = wheel_nodes(&car.wheels);
    let mut wheel_owners: BTreeMap<&str, &str> = BTreeMap::new();
    for (slot, wheel) in car.wheels.each() {
        let Some(wheel) = wheel else {
            problems.push(car_problem("E_CAR_WHEELS", format!("The {} wheel is not marked. \"Find the wheels\" does it, or choose its parts by hand.", place(slot)), format!("wheels.{slot}")));
            continue;
        };
        if wheel.parts.is_empty() {
            problems.push(car_problem("E_CAR_WHEELS", format!("The {} wheel has no parts of the model. Choose the parts that turn with it.", place(slot)), format!("wheels.{slot}.parts")));
        }
        for node in &wheel.parts {
            if !nodes.contains(node.as_str()) {
                problems.push(car_problem(
                    "E_CAR_NODE",
                    format!("The {} wheel names the part '{node}', which the model does not have.", place(slot)),
                    format!("wheels.{slot}.parts"),
                ));
            }
            if let Some(previous) = wheel_owners.insert(node, slot) {
                problems.push(car_problem(
                    "E_CAR_WHEELS",
                    format!("The part '{node}' belongs to two wheels, {} and {}. Take it out of one.", place(previous), place(slot)),
                    format!("wheels.{slot}.parts"),
                ));
            }
        }
    }
    for (node, kind) in &car.parts {
        if !nodes.contains(node.as_str()) {
            problems.push(car_problem("E_CAR_NODE", format!("The model has no part called '{node}'."), format!("parts.{node}")));
        }
        if *kind == Kind::Wheel && !wheels.contains(node) {
            problems.push(car_problem("E_CAR_WHEELS", format!("The part '{node}' is marked as a wheel but belongs to none of the four. Add it to one, or say what it is."), format!("parts.{node}")));
        }
        if *kind != Kind::Wheel && wheels.contains(node) {
            problems.push(car_problem("E_CAR_PART", format!("The part '{node}' belongs to a wheel and is marked as something else too. Choose one of the two."), format!("parts.{node}")));
        }
    }
    for (node, _) in &car.turns {
        if !nodes.contains(node.as_str()) {
            problems.push(car_problem("E_CAR_NODE", format!("The model has no part called '{node}'."), format!("turns.{node}")));
        }
        if !matches!(car.parts.get(node), Some(Kind::SteeringWheel | Kind::NeedleSpeed | Kind::NeedleRpm)) {
            problems.push(car_problem("E_CAR_TURN", format!("Only a steering wheel or needle can turn; '{node}' is not one."), format!("turns.{node}")));
        }
    }
    for kind in [Kind::SteeringWheel, Kind::NeedleSpeed, Kind::NeedleRpm] {
        let nodes: Vec<&String> = car.parts.iter().filter(|(_, value)| **value == kind).map(|(node, _)| node).collect();
        if nodes.is_empty() {
            continue;
        }
        let turns: Vec<&crate::car::Turn> = nodes.iter().filter_map(|node| car.turns.get(*node)).collect();
        if turns.is_empty() {
            problems.push(car_problem("E_CAR_TURN", format!("The {} has no way to turn yet. Mark its part again as that; the usual turn then comes with it.", turning(kind)), format!("parts.{}", nodes[0])));
        } else if turns.iter().any(|turn| *turn != turns[0]) {
            problems.push(car_problem("E_CAR_TURN", format!("All parts of the {} have to turn alike.", turning(kind)), format!("parts.{}", nodes[0])));
        }
    }
    for name in car.materials.keys() {
        if !materials.contains(name.as_str()) {
            problems.push(car_problem("E_CAR_MATERIAL", format!("The model has no material called '{name}'."), format!("materials.{name}")));
        }
    }
    for (index, colour) in car.colours.iter().enumerate() {
        for name in colour.design.keys() {
            if !materials.contains(name.as_str()) {
                problems.push(car_problem(
                    "E_CAR_MATERIAL",
                    format!("The paint design names the material '{name}', which the model does not have."),
                    format!("colours.{index}.design.{name}"),
                ));
            }
        }
    }
    let has_body = model.parts.iter().any(|part| {
        !wheels.contains(&part.name)
            && match car.parts.get(&part.name) {
                Some(Kind::Hidden | Kind::Wheel) => false,
                _ => true,
            }
    });
    if !has_body {
        problems.push(car_problem("E_CAR_BODY", "Every part is a wheel or hidden, so no body is left to show.", "parts"));
    }
    problems
}

pub(crate) fn number_problems(model: &Model) -> Vec<Problem> {
    let mut problems = Vec::new();
    for part in &model.parts {
        if part.positions.iter().any(|position| !position.iter().all(|value| value.is_finite()))
            || part.normals.iter().any(|normal| !normal.iter().all(|value| value.is_finite()))
            || part.uvs.iter().any(|uv| !uv.iter().all(|value| value.is_finite()))
        {
            problems.push(model_problem("E_CAR_VERTEX", format!("The part '{}' has a broken place in its shape.", part.name), format!("parts.{}", part.name)));
        }
        for triangle in &part.triangles {
            if triangle.v.iter().any(|index| *index as usize >= part.positions.len()) {
                problems.push(model_problem("E_CAR_INDEX", format!("The part '{}' has a broken triangle.", part.name), format!("parts.{}", part.name)));
                break;
            }
            if triangle.material.is_some_and(|index| index as usize >= model.materials.len()) {
                problems.push(model_problem("E_CAR_MATERIAL", format!("The part '{}' uses a material that is not there.", part.name), format!("parts.{}", part.name)));
                break;
            }
        }
    }
    problems
}

pub(crate) fn car_problem(code: &str, message: impl Into<String>, key: impl Into<String>) -> Problem {
    Problem::new(code, message).at("car.toml").key(key)
}

pub(crate) fn model_problem(code: &str, message: impl Into<String>, key: impl Into<String>) -> Problem {
    Problem::new(code, message).at("model.glb").key(key)
}
