use std::sync::Arc;
use std::sync::Mutex;
use std::sync::atomic::{AtomicBool, Ordering};

use gtcore::job::{E_CANCELLED, Job};

#[test]
fn a_cancel_from_outside_stops_the_job_and_progress_reaches_the_owner() {
    let cancel = Arc::new(AtomicBool::new(false));
    let seen = Arc::new(Mutex::new(Vec::new()));
    let sink = seen.clone();
    let job = Job::with_cancel(cancel.clone(), move |done, total| sink.lock().unwrap().push((done, total)));
    assert!(job.check().is_ok());
    job.report(3, 10);
    cancel.store(true, Ordering::Relaxed);
    assert_eq!(job.check().unwrap_err().code, E_CANCELLED);
    assert_eq!(*seen.lock().unwrap(), [(3, 10)]);
}
