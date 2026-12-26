mod common;

use common::*;

#[tokio::test]
async fn upload_search_detail_download_and_authz() {
    let h = start_harness("api").await;
    let alice = h.login("alice-code", "100", "alice").await;
    let bob = h.login("bob-code", "101", "bob").await;
    let pkg = make_package(&h.root, "race", "race-mod", "1.0.0", "", &[]);

    // Unauthenticated and malformed uploads.
    let unauth = http(&h.base, "POST", "/mods", None, Some(pkg.clone()), Some("application/octet-stream")).await;
    assert_eq!(unauth.status, 401);
    assert_eq!(unauth.json()["error"]["code"], "unauthorized");

    let created = http(&h.base, "POST", "/mods", Some(&alice), Some(pkg.clone()), Some("application/octet-stream")).await;
    assert_eq!(created.status, 201, "{}", String::from_utf8_lossy(&created.body));
    let body = created.json();
    assert_eq!(body["mod_id"], "race-mod");
    assert_eq!(body["version"], "1.0.0");
    assert_eq!(body["sha256"], gtcore::sha256_hex(&pkg));
    assert_eq!(body["scan_ok"], true);
    assert_eq!(body["review_state"], "pending");
    h.approve("race-mod", "1.0.0");

    let duplicate = http(&h.base, "POST", "/mods", Some(&alice), Some(pkg.clone()), Some("application/octet-stream")).await;
    assert_eq!(duplicate.status, 409);
    assert_eq!(duplicate.json()["error"]["code"], "mod_exists");

    // Another user cannot publish a version to Alice's mod.
    let pkg2 = make_package(&h.root, "race2", "race-mod", "1.1.0", "", &[]);
    let forbidden = http(&h.base, "POST", "/mods/race-mod/versions", Some(&bob), Some(pkg2.clone()), Some("application/octet-stream")).await;
    assert_eq!(forbidden.status, 403);
    assert_eq!(forbidden.json()["error"]["code"], "not_owner");

    let v2 = http(&h.base, "POST", "/mods/race-mod/versions", Some(&alice), Some(pkg2.clone()), Some("application/octet-stream")).await;
    assert_eq!(v2.status, 201);
    assert_eq!(v2.json()["version"], "1.1.0");
    // Sandboxed and nothing new: live without a person.
    assert_eq!(v2.json()["review_state"], "approved");
    let dup_v2 = http(&h.base, "POST", "/mods/race-mod/versions", Some(&alice), Some(pkg2), Some("application/octet-stream")).await;
    assert_eq!(dup_v2.status, 409);
    assert_eq!(dup_v2.json()["error"]["code"], "version_exists");

    let search = http(&h.base, "GET", "/mods?q=race&page=1&per_page=10", None, None, None).await;
    assert_eq!(search.status, 200);
    let found = search.json();
    assert_eq!(found["total"], 1);
    assert_eq!(found["mods"][0]["id"], "race-mod");
    assert_eq!(found["mods"][0]["latest_version"], "1.1.0");
    assert_eq!(found["mods"][0]["unsafe"], false);
    assert_eq!(found["mods"][0]["ratings"]["count"], 0);

    let none = http(&h.base, "GET", "/mods?q=does-not-exist", None, None, None).await;
    assert_eq!(none.status, 200);
    assert_eq!(none.json()["total"], 0);

    let detail = http(&h.base, "GET", "/mods/race-mod", None, None, None).await;
    assert_eq!(detail.status, 200);
    let d = detail.json();
    assert_eq!(d["versions"].as_array().unwrap().len(), 2);
    assert_eq!(d["versions"][0]["version"], "1.1.0");

    let download = http(&h.base, "GET", "/mods/race-mod/1.0.0/download", None, None, None).await;
    assert_eq!(download.status, 200);
    assert_eq!(download.body, pkg);
    assert_eq!(download.header("x-content-sha256"), Some(gtcore::sha256_hex(&pkg).as_str()));

    let missing_version = http(&h.base, "GET", "/mods/race-mod/9.9.9/download", None, None, None).await;
    assert_eq!(missing_version.status, 404);
    let missing_mod = http(&h.base, "GET", "/mods/no-such-mod/1.0.0/download", None, None, None).await;
    assert_eq!(missing_mod.status, 404);

    // Missing package file behind existing metadata is also 404.
    let rel: String = h
        .state
        .db
        .find_version("race-mod", "1.0.0")
        .unwrap()
        .unwrap()
        .package_path;
    h.state.storage.remove_relative(&rel);
    let missing_file = http(&h.base, "GET", "/mods/race-mod/1.0.0/download", None, None, None).await;
    assert_eq!(missing_file.status, 404);
    assert_eq!(missing_file.json()["error"]["code"], "package_missing");
}

#[tokio::test]
async fn search_pagination_and_package_size_cap() {
    let h = start_harness_with("api-cap", |config| config.max_upload_bytes = 1024).await;
    let alice = h.login("cap-code", "100", "alice").await;
    let big = vec![b'x'; 2048];
    let too_big = http(&h.base, "POST", "/mods", Some(&alice), Some(big), Some("application/octet-stream")).await;
    assert_eq!(too_big.status, 413);
    assert_eq!(too_big.json()["error"]["code"], "payload_too_large");
}


#[tokio::test]
async fn download_rate_limit_and_small_json_body_limit() {
    let h = start_harness_with("api-limits", |config| config.download_rate_limit = 1).await;
    let alice = h.login("limits-code", "100", "alice").await;
    let pkg = make_package(&h.root, "limits", "limits-mod", "0.1.0", "", &[]);
    let up = http(&h.base, "POST", "/mods", Some(&alice), Some(pkg), Some("application/octet-stream")).await;
    assert_eq!(up.status, 201);
    h.approve("limits-mod", "0.1.0");
    let first = http(&h.base, "GET", "/mods/limits-mod/0.1.0/download", None, None, None).await;
    assert_eq!(first.status, 200);
    let second = http(&h.base, "GET", "/mods/limits-mod/0.1.0/download", None, None, None).await;
    assert_eq!(second.status, 429);

    let huge = vec![b' '; 20 * 1024];
    let exchange = http(&h.base, "POST", "/auth/exchange", None, Some(huge), Some("application/json")).await;
    assert_eq!(exchange.status, 413);
    assert_eq!(exchange.json()["error"]["code"], "payload_too_large");
}
