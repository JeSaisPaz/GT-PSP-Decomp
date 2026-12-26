use gtcore::converters::ConverterRegistry;
use gtcore::recipe::{
    E_RECIPE_CONVERTER, E_RECIPE_FIELD, E_RECIPE_GRAPH, E_RECIPE_PARSE, E_RECIPE_PATH, RECIPE_SCHEMA,
    Recipe, RecipeOutput, RecipeSource, RecipeStep, SourceFormat, StepOp,
};

fn sha() -> String {
    "a".repeat(64)
}

fn valid_recipe() -> Recipe {
    Recipe {
        schema: RECIPE_SCHEMA.to_string(),
        id: "extract_sample".to_string(),
        title: "Extract a sample file".to_string(),
        source: RecipeSource {
            format: SourceFormat::ExtractedDir,
            sha256: sha(),
        },
        steps: vec![
            RecipeStep {
                op: StepOp::Extract,
                converter: None,
                input: "sample.txt".to_string(),
                output: "raw".to_string(),
            },
            RecipeStep {
                op: StepOp::Convert,
                converter: Some("latin1-to-utf8".to_string()),
                input: "raw".to_string(),
                output: "utf8".to_string(),
            },
            RecipeStep {
                op: StepOp::Reencode,
                converter: Some("zstd-compress".to_string()),
                input: "utf8".to_string(),
                output: "final".to_string(),
            },
        ],
        outputs: vec![RecipeOutput {
            artifact: "final".to_string(),
            path: "text/sample.txt.zst".to_string(),
        }],
    }
}

#[test]
fn valid_recipe_roundtrips_and_hashes_stably() {
    let recipe = valid_recipe();
    recipe.validate().unwrap();
    let text = recipe.to_json();
    let parsed = Recipe::parse_str(&text).unwrap();
    assert_eq!(parsed, recipe);
    assert_eq!(parsed.hash(), recipe.hash());
    assert_eq!(recipe.hash().len(), 64);
}

#[test]
fn executable_or_unknown_fields_are_rejected() {
    let base = serde_json::to_value(valid_recipe()).unwrap();

    let mut with_command = base.clone();
    with_command["steps"][0]["command"] = serde_json::json!("rm -rf /");
    assert_eq!(Recipe::from_value(&with_command).unwrap_err().code, E_RECIPE_PARSE);

    let mut top_exec = base.clone();
    top_exec["exec"] = serde_json::json!("/bin/sh");
    assert_eq!(Recipe::from_value(&top_exec).unwrap_err().code, E_RECIPE_PARSE);

    let mut top_script = base.clone();
    top_script["script"] = serde_json::json!("evil.sh");
    assert_eq!(Recipe::from_value(&top_script).unwrap_err().code, E_RECIPE_PARSE);

    let mut exec_op = base.clone();
    exec_op["steps"] = serde_json::json!([
        { "op": "exec", "input": "a", "output": "b" }
    ]);
    let error = Recipe::from_value(&exec_op).unwrap_err();
    assert_eq!(error.code, E_RECIPE_PARSE);

    let mut shell_converter = base.clone();
    shell_converter["steps"][1]["converter"] = serde_json::json!("/bin/sh -c id");
    assert_eq!(Recipe::from_value(&shell_converter).unwrap_err().code, E_RECIPE_CONVERTER);

    let mut missing_converter = base.clone();
    missing_converter["steps"][1].as_object_mut().unwrap().remove("converter");
    assert_eq!(Recipe::from_value(&missing_converter).unwrap_err().code, E_RECIPE_CONVERTER);
}

#[test]
fn path_escapes_and_unsafe_outputs_are_rejected() {
    let base = serde_json::to_value(valid_recipe()).unwrap();

    let mut bad_input = base.clone();
    bad_input["steps"][0]["input"] = serde_json::json!("../secret");
    assert_eq!(Recipe::from_value(&bad_input).unwrap_err().code, E_RECIPE_PATH);

    let mut absolute_input = base.clone();
    absolute_input["steps"][0]["input"] = serde_json::json!("/etc/passwd");
    assert_eq!(Recipe::from_value(&absolute_input).unwrap_err().code, E_RECIPE_PATH);

    let mut backslash = base.clone();
    backslash["steps"][0]["input"] = serde_json::json!("a\\b");
    assert_eq!(Recipe::from_value(&backslash).unwrap_err().code, E_RECIPE_PATH);

    let mut bad_output = base.clone();
    bad_output["outputs"][0]["path"] = serde_json::json!("../escape.txt");
    assert_eq!(Recipe::from_value(&bad_output).unwrap_err().code, E_RECIPE_PATH);

    let mut absolute_output = base.clone();
    absolute_output["outputs"][0]["path"] = serde_json::json!("/tmp/escape.txt");
    assert_eq!(Recipe::from_value(&absolute_output).unwrap_err().code, E_RECIPE_PATH);

    let mut colon_output = base.clone();
    colon_output["outputs"][0]["path"] = serde_json::json!("C:/escape");
    assert_eq!(Recipe::from_value(&colon_output).unwrap_err().code, E_RECIPE_PATH);
}

#[test]
fn graph_errors_and_field_validation() {
    let base = serde_json::to_value(valid_recipe()).unwrap();

    let mut unknown_input = base.clone();
    unknown_input["steps"][1]["input"] = serde_json::json!("not_produced");
    assert_eq!(Recipe::from_value(&unknown_input).unwrap_err().code, E_RECIPE_GRAPH);

    let mut unknown_output = base.clone();
    unknown_output["outputs"][0]["artifact"] = serde_json::json!("missing");
    assert_eq!(Recipe::from_value(&unknown_output).unwrap_err().code, E_RECIPE_GRAPH);

    let mut duplicate_path = base.clone();
    duplicate_path["outputs"] = serde_json::json!([
        { "artifact": "final", "path": "same.bin" },
        { "artifact": "final", "path": "same.bin" }
    ]);
    assert_eq!(Recipe::from_value(&duplicate_path).unwrap_err().code, E_RECIPE_FIELD);

    let mut bad_schema = base.clone();
    bad_schema["schema"] = serde_json::json!("other");
    assert_eq!(Recipe::from_value(&bad_schema).unwrap_err().code, E_RECIPE_FIELD);

    let mut bad_sha = base.clone();
    bad_sha["source"]["sha256"] = serde_json::json!("ABCD");
    assert_eq!(Recipe::from_value(&bad_sha).unwrap_err().code, E_RECIPE_FIELD);

    let mut bad_id = base.clone();
    bad_id["id"] = serde_json::json!("Bad Id");
    assert_eq!(Recipe::from_value(&bad_id).unwrap_err().code, E_RECIPE_FIELD);

    let mut extract_converter = base.clone();
    extract_converter["steps"][0]["converter"] = serde_json::json!("identity");
    assert_eq!(Recipe::from_value(&extract_converter).unwrap_err().code, E_RECIPE_FIELD);

    let mut no_outputs = base.clone();
    no_outputs["outputs"] = serde_json::json!([]);
    assert_eq!(Recipe::from_value(&no_outputs).unwrap_err().code, E_RECIPE_FIELD);
}

#[test]
fn custom_converter_registry_can_validate_an_extension() {
    let mut recipe = valid_recipe();
    recipe.steps[1].converter = Some("reverse-bytes".to_string());
    assert_eq!(recipe.validate().unwrap_err().code, E_RECIPE_CONVERTER);

    let mut registry = ConverterRegistry::builtin();
    registry.register(StepOp::Convert, "reverse-bytes", Box::new(|input| {
        let mut out = input.to_vec();
        out.reverse();
        Ok(out)
    }));
    recipe.validate_with(|op, name| registry.has(op, name)).unwrap();
}
