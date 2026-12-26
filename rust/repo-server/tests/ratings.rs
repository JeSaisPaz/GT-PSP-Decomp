mod common;

use common::*;

#[tokio::test]
async fn ratings_are_1_to_5_single_per_user_and_update_in_place() {
    let h = start_harness("ratings").await;
    let alice = h.login("rate-alice-code", "100", "alice").await;
    let bob = h.login("rate-bob-code", "101", "bob").await;
    let admin = h.login("rate-admin-code", "42", "admin").await;
    let pkg = make_package(&h.root, "rate", "rate-mod", "0.1.0", "", &[]);
    let up = http(&h.base, "POST", "/mods", Some(&alice), Some(pkg), Some("application/octet-stream")).await;
    assert_eq!(up.status, 201);
    h.approve("rate-mod", "0.1.0");

    let post_rating = |token: Option<String>, rating: i64| {
        let base = h.base.clone();
        async move {
            http(
                &base,
                "POST",
                "/mods/rate-mod/0.1.0/ratings",
                token.as_deref(),
                Some(serde_json::json!({"rating": rating}).to_string().into_bytes()),
                Some("application/json"),
            )
            .await
        }
    };

    let unauth = post_rating(None, 5).await;
    assert_eq!(unauth.status, 401);

    let first = post_rating(Some(alice.clone()), 5).await;
    assert_eq!(first.status, 200);
    assert_eq!(first.json()["average"], 5.0);
    assert_eq!(first.json()["count"], 1);

    // Same user updates the existing rating: count remains 1.
    let updated = post_rating(Some(alice.clone()), 3).await;
    assert_eq!(updated.status, 200);
    assert_eq!(updated.json()["average"], 3.0);
    assert_eq!(updated.json()["count"], 1);

    let second = post_rating(Some(bob.clone()), 5).await;
    assert_eq!(second.status, 200);
    assert_eq!(second.json()["average"], 4.0);
    assert_eq!(second.json()["count"], 2);

    let summary = http(&h.base, "GET", "/mods/rate-mod/0.1.0/ratings", None, None, None).await;
    assert_eq!(summary.status, 200);
    assert_eq!(summary.json()["average"], 4.0);
    assert_eq!(summary.json()["count"], 2);

    let detail = http(&h.base, "GET", "/mods/rate-mod", None, None, None).await;
    assert_eq!(detail.json()["mod_data"]["ratings"]["average"], 4.0);
    assert_eq!(detail.json()["versions"][0]["ratings"]["count"], 2);
    let search = http(&h.base, "GET", "/mods?q=rate-mod", None, None, None).await;
    assert_eq!(search.json()["mods"][0]["ratings"]["average"], 4.0);

    for bad in [0i64, 6, -1] {
        let resp = post_rating(Some(alice.clone()), bad).await;
        assert_eq!(resp.status, 400, "rating {bad} should be rejected");
        assert_eq!(resp.json()["error"]["code"], "invalid_rating");
    }

    // Database CHECK constraint independently prevents out-of-range values.
    let constraint = h.state.db.conn().execute(
        "INSERT INTO ratings (mod_id, version, user_id, rating, created_at, updated_at) VALUES ('rate-mod','0.1.0',999,0,0,0)",
        [],
    );
    assert!(constraint.is_err());

    let missing_version = http(
        &h.base,
        "POST",
        "/mods/rate-mod/9.9.9/ratings",
        Some(&alice),
        Some(br#"{"rating":5}"#.to_vec()),
        Some("application/json"),
    )
    .await;
    assert_eq!(missing_version.status, 404);

    // Ratings on a removed mod are hidden/404.
    let patch = http(
        &h.base,
        "PATCH",
        "/mods/rate-mod/status",
        Some(&admin),
        Some(br#"{"status":"removed"}"#.to_vec()),
        Some("application/json"),
    )
    .await;
    assert_eq!(patch.status, 200);
    let removed = post_rating(Some(alice), 4).await;
    assert_eq!(removed.status, 404);
    let removed_summary = http(&h.base, "GET", "/mods/rate-mod/0.1.0/ratings", None, None, None).await;
    assert_eq!(removed_summary.status, 404);
}


#[tokio::test]
async fn rating_writes_are_rate_limited_per_user() {
    let h = start_harness_with("rating-rate", |config| config.rating_rate_limit = 1).await;
    let alice = h.login("rr-code", "100", "alice").await;
    let pkg = make_package(&h.root, "rr", "rr-mod", "0.1.0", "", &[]);
    let up = http(&h.base, "POST", "/mods", Some(&alice), Some(pkg), Some("application/octet-stream")).await;
    assert_eq!(up.status, 201);
    h.approve("rr-mod", "0.1.0");
    let body = br#"{"rating":4}"#.to_vec();
    let first = http(&h.base, "POST", "/mods/rr-mod/0.1.0/ratings", Some(&alice), Some(body.clone()), Some("application/json")).await;
    assert_eq!(first.status, 200);
    let second = http(&h.base, "POST", "/mods/rr-mod/0.1.0/ratings", Some(&alice), Some(body), Some("application/json")).await;
    assert_eq!(second.status, 429);
    assert_eq!(second.json()["error"]["code"], "rate_limited");
}
