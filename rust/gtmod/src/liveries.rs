//! The cars of a mod's liveries (`gtcore::livery`): each livery becomes a new car like the one it is for. The launcher
//! paints it; the game gives it the car's name in front of the livery's and the car's dealer.

use std::collections::BTreeMap;
use std::path::Path;

use gtcore::Manifest;
use gtcore::livery::{self, E_LIVERY, MADE};

use crate::json::{Diagnostic, PatchGroup, PatchOp};

pub fn cars(mod_root: &Path, manifest: &Manifest) -> Result<Option<PatchGroup>, Diagnostic> {
    let liveries = livery::read(mod_root).map_err(|e| Diagnostic::simple(&e.code, e.message))?;
    if let Some(livery) = liveries.iter().find(|livery| livery.of_mod().is_some()) {
        let why = format!("liveries/{}.toml: car: {} is a mod's car; only the game's own cars can be painted yet", livery.id, livery.car);
        return Err(Diagnostic::simple(E_LIVERY, why));
    }
    let ops: Vec<PatchOp> = liveries
        .into_iter()
        .map(|livery| {
            let made = format!("{MADE}{}", livery.id);
            let row = livery::car_id(&manifest.id, &livery.id, &livery.car);
            let fields = [
                ("like", livery.car),
                ("name", livery.name.clone()),
                ("model", made.clone()),
                ("colourName0", livery.name),
                ("colourRgb0", livery.base),
                ("colourPicture0", made),
            ];
            PatchOp {
                op: "upsert".into(),
                row: Some(row),
                key: None,
                fields: Some(fields.map(|(name, value)| (name.to_string(), value.into())).into_iter().collect::<BTreeMap<_, _>>()),
                element: None,
                value: None,
            }
        })
        .collect();
    Ok((!ops.is_empty()).then(|| PatchGroup { format: "gt.content.v1".into(), table: "car".into(), ops }))
}
