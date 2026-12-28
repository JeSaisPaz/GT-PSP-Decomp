//! The GT Beyond Workshop as a program sees it: [`source`] lists and downloads mods, [`publish`] signs in and sends
//! them. The server is not trusted: what it answers is bounded and checked. No window code.

pub mod publish;
pub mod source;

/// The Workshop's server.
pub const DEFAULT_SERVER: &str = "https://gt.android-dev-network.win";
