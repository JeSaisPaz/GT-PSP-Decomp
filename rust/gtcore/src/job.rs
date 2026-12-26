//! A long job (disc check, copy, art conversion, build): the flag that cancels it and the
//! callback that hears how far it is. The caller keeps a clone of `cancel` and runs the job
//! off its UI thread.

use std::sync::Arc;
use std::sync::atomic::{AtomicBool, Ordering};

use crate::{CoreError, Result};

pub const E_CANCELLED: &str = "E_CANCELLED";

pub struct Job {
    pub cancel: Arc<AtomicBool>,
    progress: Box<dyn Fn(u64, u64) + Send + Sync>,
}

impl Job {
    /// A job cancelled through a flag the caller already holds.
    pub fn with_cancel(cancel: Arc<AtomicBool>, progress: impl Fn(u64, u64) + Send + Sync + 'static) -> Self {
        Self { cancel, progress: Box::new(progress) }
    }

    pub fn new(progress: impl Fn(u64, u64) + Send + Sync + 'static) -> Self {
        Self::with_cancel(Arc::default(), progress)
    }

    /// `Err(E_CANCELLED)` once cancelled. Call it between pieces of work.
    pub fn check(&self) -> Result<()> {
        if self.cancel.load(Ordering::Relaxed) {
            return Err(CoreError::new(E_CANCELLED, "cancelled"));
        }
        Ok(())
    }

    /// `done` of `total`, in the job's own unit (bytes, files, objects).
    pub fn report(&self, done: u64, total: u64) {
        (self.progress)(done, total);
    }
}

/// A job nobody watches and nobody cancels.
impl Default for Job {
    fn default() -> Self {
        Self::new(|_, _| {})
    }
}
