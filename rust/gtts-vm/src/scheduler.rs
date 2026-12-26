//! Deterministic thread group / scheduler state (HThreadGroup order and wake semantics).

use std::collections::VecDeque;

use crate::frame::ThreadId;

#[derive(Debug, Clone)]
pub struct GroupOutcome {
    pub results: Vec<(ThreadId, crate::value::Value)>,
    pub pending: Vec<ThreadId>,
    pub slices_used: u32,
}

#[derive(Debug, Clone, Default)]
pub struct Scheduler {
    queue: VecDeque<ThreadId>,
    current: Option<ThreadId>,
}

impl Scheduler {
    pub fn new() -> Self {
        Scheduler { queue: VecDeque::new(), current: None }
    }

    pub fn enqueue(&mut self, thread: ThreadId) {
        if !self.queue.contains(&thread) {
            self.queue.push_back(thread);
        }
    }

    pub fn clear(&mut self) {
        self.queue.clear();
        self.current = None;
    }

    pub fn current(&self) -> Option<ThreadId> {
        self.current
    }

    pub fn set_current(&mut self, thread: Option<ThreadId>) {
        self.current = thread;
    }

    pub fn queue(&self) -> &VecDeque<ThreadId> {
        &self.queue
    }

    pub fn pop_next(&mut self) -> Option<ThreadId> {
        let next = self.queue.pop_front();
        self.current = next;
        next
    }

    pub fn push_back(&mut self, thread: ThreadId) {
        self.queue.push_back(thread);
    }

    pub fn is_empty(&self) -> bool {
        self.queue.is_empty()
    }

    pub fn len(&self) -> usize {
        self.queue.len()
    }
}
