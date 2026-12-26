mod common;

use common::*;

#[tokio::test]
async fn moderation_requires_admin_hides_mods_and_writes_audit() {
    let h = start_harness("moderation").await;
    let alice = h.login("mod-alice-code", "100", "alice").await;
    let admin = h.login("mod-admin-code", "42", "admin").await;
    let pkg = make_package(&h.root, "mod", "mod-mod", "0.1.0", "", &[]);
    let up = http(&h.base, "POST", "/mods", Some(&alice), Some(pkg), Some("application/octet-stream")).await;
    assert_eq!(up.status, 201);
    h.approve("mod-mod", "0.1.0");

    let patch_body = |status: &str| serde_json::json!({"status": status, "note": "test moderation"}).to_string().into_bytes();
    let unauth = http(&h.base, "PATCH", "/mods/mod-mod/status", None, Some(patch_body("unlisted")), Some("application/json")).await;
    assert_eq!(unauth.status, 401);
    let non_admin = http(&h.base, "PATCH", "/mods/mod-mod/status", Some(&alice), Some(patch_body("unlisted")), Some("application/json")).await;
    assert_eq!(non_admin.status, 403);
    assert_eq!(non_admin.json()["error"]["code"], "admin_required");

    let unlisted = http(&h.base, "PATCH", "/mods/mod-mod/status", Some(&admin), Some(patch_body("unlisted")), Some("application/json")).await;
    assert_eq!(unlisted.status, 200);
    assert_eq!(unlisted.json()["status"], "unlisted");

    let search = http(&h.base, "GET", "/mods?q=mod-mod", None, None, None).await;
    assert_eq!(search.json()["total"], 0);
    let detail_user = http(&h.base, "GET", "/mods/mod-mod", None, None, None).await;
    assert_eq!(detail_user.status, 404);
    let detail_bad_token = http(&h.base, "GET", "/mods/mod-mod", Some("bogus.invalid"), None, None).await;
    assert_eq!(detail_bad_token.status, 404, "hidden mod must not leak existence via 401");
    let missing_bad_token = http(&h.base, "GET", "/mods/no-such-mod", Some("bogus.invalid"), None, None).await;
    assert_eq!(missing_bad_token.status, 404);
    let dl_user = http(&h.base, "GET", "/mods/mod-mod/0.1.0/download", None, None, None).await;
    assert_eq!(dl_user.status, 404);
    let detail_admin = http(&h.base, "GET", "/mods/mod-mod", Some(&admin), None, None).await;
    assert_eq!(detail_admin.status, 200);
    assert_eq!(detail_admin.json()["mod_data"]["status"], "unlisted");

    let audit = http(&h.base, "GET", "/mods/mod-mod/audit", Some(&admin), None, None).await;
    assert_eq!(audit.status, 200);
    let rows = audit.json()["audit"].as_array().unwrap().clone();
    assert_eq!(rows.len(), 2);
    assert_eq!(rows[0]["admin_login"], "admin");
    assert_eq!(rows[0]["old_status"], "active");
    assert_eq!(rows[0]["new_status"], "unlisted");
    assert_eq!(rows[0]["action"], "set_status");

    let audit_forbidden = http(&h.base, "GET", "/mods/mod-mod/audit", Some(&alice), None, None).await;
    assert_eq!(audit_forbidden.status, 403);

    let removed = http(&h.base, "PATCH", "/mods/mod-mod/status", Some(&admin), Some(patch_body("removed")), Some("application/json")).await;
    assert_eq!(removed.status, 200);
    assert_eq!(removed.json()["status"], "removed");
    let detail_user2 = http(&h.base, "GET", "/mods/mod-mod", None, None, None).await;
    assert_eq!(detail_user2.status, 404);
    let dl_user2 = http(&h.base, "GET", "/mods/mod-mod/0.1.0/download", None, None, None).await;
    assert_eq!(dl_user2.status, 404);
    let search2 = http(&h.base, "GET", "/mods?q=mod-mod", None, None, None).await;
    assert_eq!(search2.json()["total"], 0);

    let admin_audit = http(&h.base, "GET", "/admin/audit?mod_id=mod-mod", Some(&admin), None, None).await;
    assert_eq!(admin_audit.status, 200);
    assert_eq!(admin_audit.json()["audit"].as_array().unwrap().len(), 3);

    let invalid = http(&h.base, "PATCH", "/mods/mod-mod/status", Some(&admin), Some(patch_body("bogus")), Some("application/json")).await;
    assert_eq!(invalid.status, 400);
    let missing = http(&h.base, "PATCH", "/mods/missing-mod/status", Some(&admin), Some(patch_body("active")), Some("application/json")).await;
    assert_eq!(missing.status, 404);
}
