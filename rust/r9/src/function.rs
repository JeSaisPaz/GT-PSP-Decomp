//! One function: build the rewrite, run both sides on every context and fuzz variant, judge.
use crate::analysis::block_labels;
use crate::context::{self, Context};
use crate::cpu::{End, Outcome, Program, RA, Regs, SP, Side, Stack, TRANSFER_BUDGET, Unit, run};
use crate::decode::{K, decode_all};
use crate::eboot::{Eboot, LOAD, Res};
use crate::judge::{self, Undefined};
use crate::mem::{Mem, PAGE, RAM_BASE, VRAM_SIZE};
use crate::paths;
use crate::report::{Coverage, Detail, Row, SideCoverage};
use crate::rewrite::{self, Compiler, Linked};
use crate::tables::Tables;
use crate::values;
use std::collections::{HashMap, HashSet};
use std::path::{Path, PathBuf};
use std::sync::{Arc, Mutex};

pub struct Entry {
    pub addr: u32,
    pub source: PathBuf,
    pub name: String,
}

pub struct Options {
    pub contexts: usize,
    pub fuzz: u32,
    /// Capture directories in order of preference, with the name rows report.
    pub context_dirs: Vec<(PathBuf, &'static str)>,
}

pub struct Shared {
    pub root: PathBuf,
    pub eboot: Eboot,
    pub tables: Tables,
    pub compiler: Compiler,
    pub options: Options,
    pub baselines: Mutex<HashMap<PathBuf, Arc<[u8]>>>,
    /// Folder with the generated contexts of each function no capture reached.
    pub synthetic: HashMap<(u32, PathBuf), PathBuf>,
}

/// Contexts typed from headers by tools/diff/synth.py, on the oldest capture's baseline.
pub const SYNTHETIC: &str = "synthetic";

impl Shared {
    /// Contexts captured for a function: (directory with the baseline, its name, files).
    pub fn captured_files(&self, addr: u32) -> Option<(&Path, &'static str, Vec<PathBuf>)> {
        self.options.context_dirs.iter().find_map(|(dir, name)| {
            let files = context::list(&dir.join(format!("{addr:08x}")));
            (!files.is_empty()).then_some((dir.as_path(), *name, files))
        })
    }

    fn context_files(&self, entry: &Entry) -> Option<(&Path, &'static str, Vec<PathBuf>)> {
        self.captured_files(entry.addr).or_else(|| {
            let seeds = self.synthetic.get(&(entry.addr, entry.source.clone()))?;
            let baseline = &self.options.context_dirs.last()?.0;
            Some((baseline, SYNTHETIC, context::list(seeds)))
        })
    }

    fn baseline(&self, dir: &Path) -> Res<Arc<[u8]>> {
        // Held while loading: the other workers need the same one.
        let mut loaded = self.baselines.lock().unwrap();
        if let Some(b) = loaded.get(dir) {
            return Ok(b.clone());
        }
        let b: Arc<[u8]> = context::load_baseline(dir)?.into();
        loaded.insert(dir.to_owned(), b.clone());
        Ok(b)
    }
}

/// Per-thread memory image, reused across functions.
#[derive(Default)]
pub struct Worker {
    mem: Mem,
    baseline: Option<Arc<[u8]>>,
}

impl Worker {
    fn use_baseline(&mut self, b: &Arc<[u8]>) {
        if !self
            .baseline
            .as_ref()
            .is_some_and(|have| Arc::ptr_eq(have, b))
        {
            self.mem.set_base(0, b);
            self.baseline = Some(b.clone());
        }
    }

    /// Puts whole pages of the start image back to the baseline.
    fn restore(&mut self, pages: &HashSet<usize>) {
        let b = self.baseline.as_ref().unwrap();
        for &at in pages {
            self.mem.set_base(at, &b[at..at + PAGE]);
        }
    }
}

fn is_msub(word: u32) -> bool {
    word >> 26 == 0 && matches!(word & 0x3F, 0x2E | 0x2F)
}

/// Blocks resume after msub/msubu: the recompiler ends a block there.
fn msub_seeds(words: &[u32], base: u32) -> Vec<u32> {
    (base + 4..)
        .step_by(4)
        .zip(words)
        .filter(|(_, w)| is_msub(**w))
        .map(|(pc, _)| pc)
        .collect()
}

fn original_unit(eboot: &Eboot, addr: u32) -> Res<Unit> {
    let base = LOAD + addr;
    let len = eboot.function_size(addr)?.div_ceil(4).max(1) as usize;
    let words = eboot.words_at(base, len + 1)?;
    let mut ops = decode_all(words.iter().copied(), base);
    let mut seeds = msub_seeds(&words[..len], base);
    seeds.extend(eboot.pointers_into(base, base + len as u32 * 4));
    let mut labels = block_labels(&ops[..len], base, base, &seeds);
    labels.push(false);
    // The stub table is code too, but a function there is an import.
    ops.iter_mut()
        .zip(&eboot.code.ops[(addr / 4) as usize..])
        .filter(|(_, e)| e.k == K::Import)
        .for_each(|(o, e)| *o = *e);
    Ok(Unit {
        side: Some(Side::Original),
        base,
        len,
        ops,
        labels,
    })
}

fn rewrite_unit(linked: &Linked) -> Unit {
    let words = |len: usize| -> Vec<u32> {
        linked.image[..len & !3]
            .as_chunks()
            .0
            .iter()
            .map(|w| u32::from_le_bytes(*w))
            .collect()
    };
    let code = words(linked.code_len);
    let mut ops = decode_all(code.iter().copied(), rewrite::BASE);
    let seeds = msub_seeds(&code[..linked.text_len / 4], rewrite::BASE);
    let mut labels = block_labels(&ops, rewrite::BASE, linked.entry, &seeds);
    let len = ops.len();
    ops.push(crate::decode::NOP);
    labels.push(false);
    Unit {
        side: Some(Side::Rewrite),
        base: rewrite::BASE,
        len,
        ops,
        labels,
    }
}

/// Live return registers by the rewrite's C prototype (bit 0 v0, 1 v1, 2 f0).
fn return_registers(source: &str, function: &str) -> u32 {
    let mut text = String::with_capacity(source.len());
    let mut rest = source;
    while let Some(at) = rest.find("/*") {
        text += &rest[..at];
        text.push(' ');
        rest = rest[at..]
            .find("*/")
            .map_or("", |end| &rest[at + end + 2..]);
    }
    text += rest;
    let lines: Vec<&str> = text
        .lines()
        .map(|l| l.split("//").next().unwrap())
        .collect();
    let text = lines.join("\n");
    // A macro may build the name; then the first definition has to do.
    let Some(returns) = definition(&text, Some(function)).or_else(|| definition(&text, None))
    else {
        return 1;
    };
    let has = |words: &[&str]| words.iter().any(|w| returns.contains(w));
    match () {
        _ if returns.contains('*') => 1,
        _ if has(&["void"]) => 0,
        _ if has(&["u64", "s64", "long long"]) => 3,
        _ if has(&["float", "double"]) => 4,
        _ => 1,
    }
}

/// The type text in front of `function(...) {`, or of the first definition.
fn definition<'a>(text: &'a str, function: Option<&str>) -> Option<&'a str> {
    let is_word = |c: char| c.is_ascii_alphanumeric() || c == '_';
    for (open, _) in text.match_indices('(') {
        let after = &text[open + 1..];
        let brace = after.find([';', '{', '}'])?;
        if !after[brace..].starts_with('{') || !after[..brace].trim_end().ends_with(')') {
            continue;
        }
        let name = text[..open].trim_end().trim_end_matches(is_word);
        let found = &text[name.len()..open];
        if function.map_or(found.trim_end().is_empty(), |f| f != found.trim_end()) {
            continue;
        }
        let head = name
            .rfind(|c: char| !(is_word(c) || " \t*\n\r".contains(c)))
            .map_or(name, |i| &name[i + 1..]);
        let head = head.trim_start_matches(|c: char| !c.is_ascii_alphabetic() && c != '_');
        if !head.trim().is_empty() {
            // Only the last line: preprocessor lines above are not part of the type.
            return Some(head.trim_end().rsplit('\n').next().unwrap());
        }
    }
    None
}

#[derive(Clone, Copy, PartialEq)]
enum Kind {
    Context,
    Fuzz,
    /// Another test with other values in what the original reads (values.rs).
    Globals,
    Fields,
}

impl Kind {
    /// The tests verdicts were always made of; the others are counted apart.
    fn is_plain(self) -> bool {
        matches!(self, Kind::Context | Kind::Fuzz)
    }
}

pub struct Case {
    label: String,
    pub regs: Regs,
    kind: Kind,
    /// What the original may take before the test does not count.
    budget: u64,
    /// Generated stack contents: a plain read of a never-written byte invalidates the test.
    strict_stack: bool,
}

// Two outcomes per test, a handful of tests alive at once.
#[allow(clippy::large_enum_variant)]
pub enum Tested {
    Invalid {
        why: String,
        kind: Invalid,
    },
    Valid {
        original: Outcome,
        rewrite: Outcome,
        undefined: Undefined,
        verdict: judge::Verdict,
    },
}

#[derive(PartialEq)]
pub enum Invalid {
    UninitStack,
    NoReturn { proven: bool },
    Other,
}

/// A function ready to run: both sides' code and where its contexts are.
pub struct Subject<'a> {
    pub prog: Program<'a>,
    pub linked: Linked,
    /// Return registers the declared type fills; those some caller reads.
    pub declared_returns: u32,
    pub return_mask: u32,
    context_source: &'static str,
    files: Vec<PathBuf>,
    baseline: Arc<[u8]>,
    addr: u32,
}

/// (position in the row, case, result)
pub type Tests = Vec<(u32, Case, Tested)>;

/// What the two sides do differently on paths no test takes (paths.rs).
pub fn compare_paths(shared: &Shared, entry: &Entry) -> Res<Vec<String>> {
    let (eboot, tables, addr) = (&shared.eboot, &shared.tables, entry.addr);
    let linked = shared
        .compiler
        .build(&entry.source, &entry.name, addr, eboot)?;
    let prog = Program {
        eboot,
        tables,
        original: original_unit(eboot, addr)?,
        rewrite: rewrite_unit(&linked),
    };
    Ok(paths::compare(&prog, linked.entry, linked.image.len()))
}

impl<'a> Subject<'a> {
    pub fn new(shared: &'a Shared, entry: &Entry) -> Res<Subject<'a>> {
        let (eboot, tables, addr) = (&shared.eboot, &shared.tables, entry.addr);
        let linked = shared
            .compiler
            .build(&entry.source, &entry.name, addr, eboot)?;
        let source = std::fs::read(shared.root.join(&entry.source)).map_err(|e| e.to_string())?;
        let declared_returns =
            return_registers(&String::from_utf8_lossy(&source), &linked.entry_name);
        let (dir, context_source, files) = shared
            .context_files(entry)
            .ok_or_else(|| format!("no contexts for {addr:08x}"))?;
        Ok(Subject {
            prog: Program {
                eboot,
                tables,
                original: original_unit(eboot, addr)?,
                rewrite: rewrite_unit(&linked),
            },
            linked,
            declared_returns,
            return_mask: declared_returns & tables.return_mask(LOAD + addr),
            context_source,
            files,
            baseline: shared.baseline(dir)?,
            addr,
        })
    }

    /// The same function with one word of the rewrite's code replaced.
    pub fn with_word(&self, at: usize, word: u32) -> Subject<'a> {
        let mut linked = self.linked.clone();
        linked.image[at..at + 4].copy_from_slice(&word.to_le_bytes());
        Subject {
            prog: Program {
                original: self.prog.original.clone(),
                rewrite: rewrite_unit(&linked),
                ..self.prog
            },
            linked,
            files: self.files.clone(),
            baseline: self.baseline.clone(),
            ..*self
        }
    }

    fn run(&self, mem: &mut Mem, regs: &Regs, side: Side, stack: Stack, budget: u64) -> Outcome {
        let entry = match side {
            Side::Original => self.prog.original.base,
            Side::Rewrite => self.linked.entry,
        };
        run(&self.prog, mem, regs.clone(), entry, side, stack, budget)
    }

    /// Memory must hold the case's start image.
    fn test(&self, mem: &mut Mem, case: &Case) -> Tested {
        let label = &case.label;
        let original = self.run(mem, &case.regs, Side::Original, Stack::Track, case.budget);
        let taint = original.taint.as_ref();
        if case.strict_stack
            && let Some((at, size)) = taint.and_then(|t| t.flagged)
        {
            let why =
                format!("original-reads-uninit-stack: test={label} read at 0x{at:08x} size={size}");
            return Tested::Invalid {
                why,
                kind: Invalid::UninitStack,
            };
        }
        if !judge::ended(&original.end) {
            return match &original.end {
                End::NoReturn { detail, proven } => Tested::Invalid {
                    why: format!("original-no-return: test={label} {detail}"),
                    kind: Invalid::NoReturn { proven: *proven },
                },
                end => Tested::Invalid {
                    why: format!("original invalid: {}", judge::describe(end)),
                    kind: Invalid::Other,
                },
            };
        }
        let mut undefined = Undefined::default();
        // What the stack holds before the function writes it, and what returned functions leave in
        // their frames, only matter when something read it: then a second run with all of it
        // flipped shows which outputs follow it.
        if let Some(t) = taint.filter(|t| t.any) {
            let window = t.base..t.hi;
            flip(mem, window.clone());
            // Taking far longer than the first run is following them too.
            let budget = 2 * original.transfers + (1 << 20);
            let flipped = self.run(mem, &case.regs, Side::Original, Stack::FlipDead, budget);
            flip(mem, window);
            match judge::undefined_outputs(
                &mem.base,
                &original,
                &flipped,
                case.regs.get(SP),
                self.prog.tables,
            ) {
                Ok(u) => undefined = u,
                Err(what) => {
                    let why = format!(
                        "original-reads-uninit-stack: test={label} output follows never-written stack bytes ({what})"
                    );
                    return Tested::Invalid {
                        why,
                        kind: Invalid::UninitStack,
                    };
                }
            }
        }
        let rewrite = self.run(
            mem,
            &case.regs,
            Side::Rewrite,
            Stack::Ignore,
            TRANSFER_BUDGET,
        );
        let verdict = judge::compare(
            &mem.base,
            &case.regs,
            &original,
            &undefined,
            &rewrite,
            self.return_mask,
            self.prog.tables,
        );
        Tested::Valid {
            original,
            rewrite,
            undefined,
            verdict,
        }
    }

    /// The test again with other values in the globals and fields the original read. Only where the test itself agrees, once
    /// per path through the original.
    fn test_values(
        &self,
        mem: &mut Mem,
        case: &Case,
        result: &Tested,
        paths: &mut HashSet<u64>,
    ) -> Vec<(Case, Tested)> {
        let Tested::Valid {
            original, verdict, ..
        } = result
        else {
            return Vec::new();
        };
        let npert = values::perturb_count();
        if !verdict.clauses.is_empty() || (!paths.insert(original.path_hash) && npert == 0) {
            return Vec::new();
        }
        let mut out = Vec::new();
        let code =
            rewrite::BASE & !(PAGE as u32 - 1)..rewrite::BASE + self.linked.image.len() as u32;
        let blank = values::blank_page(mem, case.regs.get(SP), code);
        let mut waiting = if npert == 0 {
            values::variants(&original.reads, mem, blank)
        } else {
            Vec::new()
        };
        waiting.reverse();
        while let Some(variant) = waiting.pop() {
            let old = variant.apply(mem);
            let global = |&(a, _, _): &(u32, u32, u32)| self.prog.eboot.is_global(a);
            let (kind, name) = if variant.0.iter().any(global) {
                (Kind::Globals, "globals")
            } else {
                (Kind::Fields, "fields")
            };
            let changed = Case {
                label: format!("{} {name} {}", case.label, variant.label()),
                regs: case.regs.clone(),
                kind,
                // A changed count must not turn into minutes.
                budget: 4 * original.transfers + (1 << 16),
                strict_stack: true,
            };
            let result = self.test(mem, &changed);
            old.apply(mem);
            // One value the original cannot take: the others on their own.
            if matches!(result, Tested::Invalid { .. }) && variant.0.len() > 1 {
                waiting.extend(variant.split());
            }
            out.push((changed, result));
        }
        if npert > 0 {
            let mut seed = self.addr as u64
                ^ ((case.regs.pc as u64) << 16)
                ^ ((case.regs.get(SP) as u64) << 32);
            for b in case.label.bytes() {
                seed = seed.wrapping_mul(0x100_0000_01b3).wrapping_add(b as u64);
            }
            for (i, pv) in values::float_variants(&original.reads, mem, &case.regs, seed, npert)
                .into_iter()
                .enumerate()
            {
                let old = values::Variant(pv.mem.clone()).apply(mem);
                let mut regs = case.regs.clone();
                for (r, v) in &pv.regs {
                    if let Some(slot) = regs.fpr.get_mut(*r as usize) {
                        *slot = *v;
                    }
                }
                let changed = Case {
                    label: format!("{} mantissa{i}", case.label),
                    regs,
                    kind: Kind::Fields,
                    budget: 4 * original.transfers + (1 << 16),
                    strict_stack: true,
                };
                let result = self.test(mem, &changed);
                old.apply(mem);
                out.push((changed, result));
            }
        }
        out
    }

    /// Runs up to `contexts` recorded contexts (0 for all) and `fuzz` variants of them.
    pub fn run_all(&self, worker: &mut Worker, contexts: usize, fuzz: u32) -> Res<Tests> {
        worker.use_baseline(&self.baseline);
        let synthetic = self.context_source == SYNTHETIC;
        let used = self.used(contexts);
        let overlay = (rewrite::BASE - RAM_BASE + VRAM_SIZE) as usize;
        let overlay = overlay..overlay + self.linked.image.len();
        // Fuzz variants reuse a context's image, so they run right after it; rows list all contexts
        // first.
        let mut tested = Tests::new();
        let (mut with_values, mut paths) = (Vec::new(), HashSet::new());
        for (n, file) in self.files[..used].iter().enumerate() {
            let context = Context::load(file)?;
            let mut pages: HashSet<usize> = context.pages().map(|(at, _)| at).collect();
            context
                .pages()
                .for_each(|(at, page)| worker.mem.set_base(at, page));
            pages.extend((overlay.start / PAGE..overlay.end.div_ceil(PAGE)).map(|p| p * PAGE));
            worker.mem.set_base(overlay.start, &self.linked.image);

            let mut regs = context.regs.clone();
            // A context captured at a call the function makes to itself returns to a sentinel: the
            // recorded return address would not look like leaving it.
            if self.prog.original.contains(regs.get(RA)) {
                regs.set(RA, 0x08F0_0000);
            }
            let case = Case {
                label: format!("ctx{n}"),
                regs: regs.clone(),
                kind: Kind::Context,
                budget: TRANSFER_BUDGET,
                strict_stack: synthetic,
            };
            let result = self.test(&mut worker.mem, &case);
            with_values.extend(self.test_values(&mut worker.mem, &case, &result, &mut paths));
            tested.push((n as u32, case, result));
            for i in (0..fuzz).filter(|i| *i as usize % used == n) {
                let mut regs = regs.clone();
                let mut changes = context::fuzz(&mut regs, self.addr, i);
                changes.retain(|(at, _)| !overlay.contains(at));
                let old: Vec<(usize, u8)> = changes
                    .iter()
                    .map(|&(at, _)| (at, worker.mem.base[at]))
                    .collect();
                changes
                    .iter()
                    .for_each(|&(at, v)| worker.mem.set_base(at, &[v]));
                let case = Case {
                    label: format!("fuzz{i}"),
                    regs,
                    kind: Kind::Fuzz,
                    budget: TRANSFER_BUDGET,
                    strict_stack: true,
                };
                let result = self.test(&mut worker.mem, &case);
                with_values.extend(self.test_values(&mut worker.mem, &case, &result, &mut paths));
                tested.push((used as u32 + i, case, result));
                old.iter()
                    .for_each(|&(at, v)| worker.mem.set_base(at, &[v]));
            }
            worker.restore(&pages);
        }
        tested.sort_by_key(|t| t.0);
        tested.extend(with_values.into_iter().map(|(c, r)| (u32::MAX, c, r)));
        Ok(tested)
    }

    fn used(&self, contexts: usize) -> usize {
        match contexts {
            0 => self.files.len(),
            n => n.min(self.files.len()),
        }
    }
}

fn flip(mem: &mut Mem, window: std::ops::Range<u32>) {
    let at = (window.start - RAM_BASE + VRAM_SIZE) as usize;
    let flipped: Vec<u8> = mem.base[at..at + window.len()].iter().map(|b| !b).collect();
    mem.set_base(at, &flipped);
}

pub fn check(shared: &Shared, worker: &mut Worker, entry: &Entry) -> Res<Row> {
    let subject = Subject::new(shared, entry)?;
    let Options { contexts, fuzz, .. } = shared.options;
    let tested = subject.run_all(worker, contexts, fuzz)?;
    Ok(row(entry, &subject, subject.used(contexts), fuzz, &tested))
}

pub fn row(entry: &Entry, subject: &Subject, used: usize, fuzz: u32, tested: &Tests) -> Row {
    let prog = &subject.prog;
    let synthetic = subject.context_source == SYNTHETIC;
    let total = prog.original.block_count();
    let mut row = Row::new(entry);
    row.contexts_source = Some(subject.context_source.into());
    row.synthetic_only = synthetic;
    row.captured_contexts = if synthetic { 0 } else { subject.files.len() };
    row.synthetic_contexts = if synthetic { used } else { 0 };
    row.contexts = used;
    row.fuzz = fuzz;
    row.tests = tested.iter().filter(|t| t.1.kind.is_plain()).count();
    row.coverage_rule = if total <= 4 {
        "100% for <=4 blocks"
    } else {
        "90% of original blocks"
    }
    .into();

    let mut hit = [
        vec![false; prog.original.labels.len()],
        vec![false; prog.rewrite.labels.len()],
    ];
    let mut paths = [HashSet::new(), HashSet::new()];
    let (mut unchecked, mut no_return, mut uninit) = (None, None, false);
    for (_, case, result) in tested {
        if !case.kind.is_plain() {
            row.add_changed(case, result);
            continue;
        }
        let contexts = (case.kind == Kind::Context) as u32;
        let fuzz = 1 - contexts;
        match result {
            Tested::Invalid { why, kind } => {
                row.invalid_tests += 1;
                match kind {
                    Invalid::UninitStack => {
                        uninit = true;
                        row.original_uninit_stack += 1;
                        row.original_uninit_stack_contexts += contexts;
                        row.original_uninit_stack_fuzz += fuzz;
                    }
                    Invalid::NoReturn { proven } => {
                        row.original_no_return += 1;
                        row.original_no_return_contexts += contexts;
                        row.original_no_return_fuzz += fuzz;
                        row.original_proven_loop += *proven as u32;
                        no_return.get_or_insert_with(|| why.clone());
                    }
                    Invalid::Other => {}
                }
                if row.invalid_details.len() < 8 {
                    row.invalid_details.push(Detail {
                        test: case.label.clone(),
                        detail: why.clone(),
                    });
                }
            }
            Tested::Valid {
                original,
                rewrite,
                undefined,
                verdict,
            } => {
                row.valid_tests += 1;
                row.valid_contexts += contexts;
                row.original_trap += matches!(original.end, End::Trap { .. }) as u32;
                row.original_exit += matches!(original.end, End::Exit { .. }) as u32;
                if undefined.byte_count() != 0 {
                    row.uninit_masked_bytes
                        .insert(case.label.clone(), undefined.byte_count());
                }
                if undefined.call_count() != 0 {
                    row.uninit_masked_calls
                        .insert(case.label.clone(), undefined.call_count());
                }
                for (i, side) in [original, rewrite].into_iter().enumerate() {
                    hit[i].iter_mut().zip(&side.hit).for_each(|(a, b)| *a |= b);
                    paths[i].insert(side.path_hash);
                }
                unchecked = unchecked.or_else(|| verdict.unchecked.clone());
                if !verdict.clauses.is_empty() {
                    row.failed_tests += 1;
                    row.failed_clauses
                        .extend(verdict.clauses.iter().map(|c| c.to_string()));
                    if row.details.len() < 12 {
                        row.details.push(Detail {
                            test: case.label.clone(),
                            detail: verdict.detail.clone(),
                        });
                    }
                }
            }
        }
    }
    row.failed_clauses.sort();
    row.failed_clauses.dedup();
    let side = |i: usize, unit: &Unit| {
        let hit = hit[i].iter().filter(|&&h| h).count();
        SideCoverage::new(hit, unit.block_count(), paths[i].len())
    };
    let coverage = Coverage {
        orig: side(0, &prog.original),
        rewrite: side(1, &prog.rewrite),
    };
    let hit = coverage.orig.blocks_hit;
    row.coverage_ok = row.valid_tests > 0
        && total > 0
        && if total <= 4 {
            hit >= total
        } else {
            hit * 10 >= total * 9
        };
    row.coverage = Some(coverage);
    row.import_arg_unchecked = unchecked.is_some();
    row.status = match () {
        _ if row.valid_tests == 0 => "INCONCLUSIVE",
        _ if row.failed_tests + row.value_failed > 0 => "FAIL",
        _ if !row.coverage_ok || row.import_arg_unchecked => "PASS-LOW-COVERAGE",
        _ => "PASS",
    }
    .into();
    row.reason = unchecked
        .or(uninit.then(|| "original-reads-uninit-stack".into()))
        .or(no_return)
        .unwrap_or_default();
    let flags = [
        (row.import_arg_unchecked, "import-arg-unchecked"),
        (row.original_uninit_stack > 0, "original-reads-uninit-stack"),
        (row.original_no_return > 0, "original-no-return"),
        (row.original_proven_loop > 0, "original-proven-loop"),
        (row.original_trap > 0, "original-trap"),
        (row.original_exit > 0, "original-exit"),
    ];
    row.verdict_flags = flags
        .into_iter()
        .filter(|f| f.0)
        .map(|f| f.1.to_string())
        .collect();
    row
}

impl Row {
    /// Counted apart: the verdict on the recorded tests and their coverage stay what they were.
    fn add_changed(&mut self, case: &Case, result: &Tested) {
        self.value_tests += 1;
        match result {
            Tested::Invalid { .. } => self.value_invalid += 1,
            Tested::Valid { verdict, .. } if verdict.clauses.is_empty() => {}
            Tested::Valid { verdict, .. } => {
                self.value_failed += 1;
                let clause = if case.kind == Kind::Globals {
                    "globals"
                } else {
                    "fields"
                };
                self.failed_clauses.push(clause.into());
                if self.value_failed <= 4 {
                    self.details.push(Detail {
                        test: case.label.clone(),
                        detail: verdict.detail.clone(),
                    });
                }
            }
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn return_registers_come_from_the_first_definition() {
        let mask = |s| return_registers(s, "f");
        assert_eq!(mask("static void help(int a) { }\nu32 f(void) { }"), 1);
        assert_eq!(
            mask("static float help(int a) { }\nvoid NAME(f)(void) { }"),
            4
        );
        assert_eq!(
            mask("/* int x() { */\n#include \"a.h\"\nvoid f(int a)\n{\n}"),
            0
        );
        assert_eq!(mask("u64 f(void) {}"), 3);
        assert_eq!(
            mask("static float g(float x);\nfloat f(float x)\n{\n return x; }"),
            4
        );
        assert_eq!(mask("void *f(void) {}"), 1);
        assert_eq!(mask("extern void g(void);\nstruct Foo *f(void) { }"), 1);
        assert_eq!(mask("typedef int T;"), 1);
    }
}
