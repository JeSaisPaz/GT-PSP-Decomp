use std::sync::Arc;

use repo_server::build_router;
use repo_server::config::Config;
use repo_server::serve::serve;
use repo_server::state::AppState;

#[tokio::main]
async fn main() {
    if let Err(error) = run().await {
        // Messages never include OAuth secrets or tokens.
        eprintln!("repo-server: {error}");
        std::process::exit(1);
    }
}

async fn run() -> Result<(), String> {
    let config = Config::from_env()?;
    let bind = config.bind.clone();
    let state = AppState::new(config)?;
    let listener = tokio::net::TcpListener::bind(&bind)
        .await
        .map_err(|e| format!("cannot bind {bind}: {e}"))?;
    let local = listener.local_addr().map_err(|e| format!("local addr: {e}"))?;
    eprintln!("repo-server listening on {local}");
    let sweeper = Arc::clone(&state);
    tokio::spawn(async move {
        let mut hourly = tokio::time::interval(std::time::Duration::from_secs(3600));
        loop {
            hourly.tick().await;
            let state = Arc::clone(&sweeper);
            let _ = tokio::task::spawn_blocking(move || state.sweep(state.now())).await;
        }
    });
    tokio::spawn(repo_server::github::watch(Arc::clone(&state)));
    let stall = std::time::Duration::from_secs(state.config.stall_secs);
    let stopping = Arc::clone(&state.stopping);
    let stop = async move {
        shutdown_signal().await;
        stopping.store(true, std::sync::atomic::Ordering::Relaxed);
    };
    serve(listener, build_router(state), stall, stop).await;
    Ok(())
}

/// SIGTERM is what `systemctl stop` sends: finish the requests in flight.
async fn shutdown_signal() {
    #[cfg(unix)]
    if let Ok(mut terminate) = tokio::signal::unix::signal(tokio::signal::unix::SignalKind::terminate()) {
        tokio::select! {
            _ = terminate.recv() => {}
            _ = tokio::signal::ctrl_c() => {}
        }
        return;
    }
    let _ = tokio::signal::ctrl_c().await;
}
