//! The accept loop. `axum::serve` waits forever for a client that stops talking; this one does not.

use std::convert::Infallible;
use std::net::SocketAddr;
use std::time::Duration;

use axum::Router;
use axum::extract::{ConnectInfo, Request};
use axum::middleware::Next;
use axum::response::{IntoResponse, Response};
use hyper::body::Incoming;
use hyper_util::rt::{TokioIo, TokioTimer};
use hyper_util::server::graceful::GracefulShutdown;
use tokio::net::{TcpListener, TcpStream};
use tower_service::Service;

use crate::error::ApiError;

/// Serve until `stop` ends, then finish the requests in flight. A client gets `stall` for sending a
/// request's headers, and as long for each time it stops taking what it asked for.
pub async fn serve(listener: TcpListener, router: Router, stall: Duration, stop: impl Future<Output = ()>) {
    let connections = GracefulShutdown::new();
    let mut stop = std::pin::pin!(stop);
    loop {
        let (stream, address) = tokio::select! {
            accepted = listener.accept() => match accepted {
                Ok(accepted) => accepted,
                Err(e) => {
                    // Out of file handles, or the client left: neither may end the server.
                    eprintln!("repo-server: cannot accept a connection: {e}");
                    tokio::time::sleep(Duration::from_secs(1)).await;
                    continue;
                }
            },
            () = &mut stop => break,
        };
        give_up_stalled_writes(&stream, stall);
        let router = router.clone();
        let service = hyper::service::service_fn(move |mut request: hyper::Request<Incoming>| {
            request.extensions_mut().insert(ConnectInfo::<SocketAddr>(address));
            let mut router = router.clone();
            async move { Ok::<_, Infallible>(router.call(request).await.into_response()) }
        });
        let connection = hyper::server::conn::http1::Builder::new()
            .timer(TokioTimer::new())
            .header_read_timeout(stall)
            .serve_connection(TokioIo::new(stream), service);
        // A connection that breaks concerns nobody else.
        tokio::spawn({
            let connection = connections.watch(connection);
            async move { drop(connection.await) }
        });
    }
    connections.shutdown().await;
}

/// The kernel drops a connection whose peer takes nothing for that long.
#[cfg(target_os = "linux")]
fn give_up_stalled_writes(stream: &TcpStream, stall: Duration) {
    if let Err(e) = socket2::SockRef::from(stream).set_tcp_user_timeout(Some(stall)) {
        eprintln!("repo-server: no time limit on a connection: {e}");
    }
}

#[cfg(not(target_os = "linux"))]
fn give_up_stalled_writes(_: &TcpStream, _: Duration) {}

/// For routes that read a small body: all of it must arrive, and be answered, in time.
pub async fn answer_within(limit: Duration, request: Request, next: Next) -> Response {
    tokio::time::timeout(limit, next.run(request)).await.unwrap_or_else(|_| {
        ApiError::new(axum::http::StatusCode::REQUEST_TIMEOUT, "too_slow", "the request arrives too slowly").into_response()
    })
}
