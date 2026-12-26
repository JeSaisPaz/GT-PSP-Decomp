mod common;

use common::*;

#[tokio::test]
async fn reports_are_deduped_and_rate_limited_per_reporter() {
    let h = start_harness_with("reports", |config| config.report_rate_limit = 3).await;
    let alice = h.login("report-code", "100", "alice").await;
    let bob = h.login("report-bob-code", "101", "bob").await;
    let pkg = make_package(&h.root, "report", "report-mod", "0.1.0", "", &[]);
    let up = http(&h.base, "POST", "/mods", Some(&alice), Some(pkg), Some("application/octet-stream")).await;
    assert_eq!(up.status, 201);
    h.approve("report-mod", "0.1.0");

    let body = serde_json::json!({"reason": "stolen_asset", "details": "suspicious"}).to_string().into_bytes();
    let first = http(&h.base, "POST", "/mods/report-mod/0.1.0/report", Some(&alice), Some(body.clone()), Some("application/json")).await;
    assert_eq!(first.status, 201, "{}", String::from_utf8_lossy(&first.body));
    assert_eq!(first.json()["status"], "open");
    // A duplicate still consumes quota (it cannot bypass the limiter).
    let duplicate = http(&h.base, "POST", "/mods/report-mod/0.1.0/report", Some(&alice), Some(body), Some("application/json")).await;
    assert_eq!(duplicate.status, 409);
    assert_eq!(duplicate.json()["error"]["code"], "duplicate_report");

    // Second request slot consumed by duplicate; third distinct uses the last slot.
    let second_reason = serde_json::json!({"reason": "broken", "details": ""}).to_string().into_bytes();
    let second = http(&h.base, "POST", "/mods/report-mod/0.1.0/report", Some(&alice), Some(second_reason), Some("application/json")).await;
    assert_eq!(second.status, 201);
    let third_reason = serde_json::json!({"reason": "spam", "details": ""}).to_string().into_bytes();
    let third = http(&h.base, "POST", "/mods/report-mod/0.1.0/report", Some(&alice), Some(third_reason), Some("application/json")).await;
    assert_eq!(third.status, 429);
    assert_eq!(third.json()["error"]["code"], "rate_limited");

    // Missing mod/version (fresh reporter) and invalid reason are rejected.
    let missing = http(
        &h.base,
        "POST",
        "/mods/no-such-mod/0.1.0/report",
        Some(&bob),
        Some(br#"{"reason":"spam"}"#.to_vec()),
        Some("application/json"),
    )
    .await;
    assert_eq!(missing.status, 404);
    let unknown_version = http(
        &h.base,
        "POST",
        "/mods/report-mod/9.9.9/report",
        Some(&bob),
        Some(br#"{"reason":"broken"}"#.to_vec()),
        Some("application/json"),
    )
    .await;
    assert_eq!(unknown_version.status, 404);
    let invalid = http(
        &h.base,
        "POST",
        "/mods/report-mod/0.1.0/report",
        Some(&bob),
        Some(br#"{"reason":"bad reason!"}"#.to_vec()),
        Some("application/json"),
    )
    .await;
    assert_eq!(invalid.status, 400);
}
