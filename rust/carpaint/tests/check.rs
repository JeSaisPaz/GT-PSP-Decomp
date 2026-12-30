mod cars;

use carpaint::check_car as check;
use carpaint::car::Kind;

fn has(problems: &[carpaint::Problem], code: &str, warning: bool) -> bool {
    problems.iter().any(|p| p.code == code && p.is_warning() == warning)
}

#[test]
fn accepts_a_small_car_with_matching_wheelbase() {
    let problems = check(&cars::manifest(), &cars::small_car(), Some(2.6));
    assert!(problems.is_empty(), "valid car: {problems:?}");
}

#[test]
fn locates_missing_wheels_and_unknown_nodes() {
    let mut car = cars::manifest();
    car.wheels.fl = None;
    car.parts.insert("not_in_the_model".into(), Kind::Glass);
    let problems = check(&car, &cars::small_car(), None);
    assert!(problems.iter().any(|p| p.code == "E_CAR_WHEELS" && p.key.as_deref() == Some("wheels.fl")));
    assert!(problems.iter().any(|p| p.code == "E_CAR_NODE" && p.key.as_deref() == Some("parts.not_in_the_model")));
}

#[test]
fn warns_about_tiny_models_and_excessive_triangles() {
    let mut tiny = cars::model();
    for part in &mut tiny.parts {
        for position in &mut part.positions {
            for value in position {
                *value *= 0.01;
            }
        }
    }
    let problems = check(&cars::manifest(), &carmesh::write_glb(&tiny), None);
    assert!(has(&problems, "E_CAR_SIZE", true), "tiny model: {problems:?}");

    let mut dense = cars::model();
    let triangles = dense.parts[0].triangles.clone();
    dense.parts[0].triangles = (0..21_000).flat_map(|_| triangles.iter().copied()).collect();
    let problems = check(&cars::manifest(), &carmesh::write_glb(&dense), None);
    assert!(has(&problems, "E_CAR_TRIANGLES", true), "dense model: {problems:?}");
}

#[test]
fn rejects_a_model_beyond_the_game_reach() {
    let mut huge = cars::model();
    for part in &mut huge.parts {
        for position in &mut part.positions {
            for value in position {
                *value *= 100.0;
            }
        }
    }
    let problems = check(&cars::manifest(), &carmesh::write_glb(&huge), None);
    assert!(has(&problems, "E_CAR_SIZE", false), "huge model: {problems:?}");
}

#[test]
fn warns_when_wheelbase_is_more_than_a_tenth_off_like() {
    let problems = check(&cars::manifest(), &cars::small_car(), Some(3.0));
    assert!(has(&problems, "W_CAR_WHEELBASE", true), "wheelbase: {problems:?}");
}

#[test]
fn malformed_glb_is_a_located_problem_not_a_panic() {
    let problems = check(&cars::manifest(), b"not a glb", None);
    assert!(problems.iter().any(|p| p.code == "E_CAR_GLB" && p.file.as_deref() == Some("model.glb")));
}
