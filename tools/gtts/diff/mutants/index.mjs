// Reference trace and deliberate mutants for the G4 differential comparator self-test.
// Each mutant breaks one observable VM behaviour and must be detected (FAIL) with the
// expected clause(s). Reference traces are gtts-trace-v1 and validated by selftest.mjs.

export const SHA = 'a'.repeat(64);

export function num(kind, bits) {
  return { t: 'num', kind, bits };
}
export const int = (n) => num('int', '0x' + (n >>> 0).toString(16).padStart(8, '0'));
export const str = (v) => ({ t: 'string', v });
export const ref = (id) => ({ t: 'ref', id });
export const weak = (id, live = true) => ({ t: 'weak', id, live });
export const bool = (v) => ({ t: 'bool', v });
export const nil = () => ({ t: 'nil' });
export const undef = () => ({ t: 'undef' });
export const voidv = () => ({ t: 'void' });

export function buildReferenceTrace(engine = 'gtts', adhocVm = 'gtts') {
  const o1 = { type: 'array', items: [int(1), str('a')] };
  const o2 = { type: 'map', entries: [{ key: str('k'), value: ref('o1') }] };
  const o3 = { type: 'object', fields: { count: int(3), name: str('test') } };
  const o4 = { type: 'object', fields: { message: str('bad') } };
  const o5 = { type: 'closure', code: 'root/1:FUNCTION_DEFINE', name: 'inner' };

  const entryThread = {
    id: 1,
    state: 'ready',
    pc: 0,
    line: 1,
    callDepth: 0,
    basePc: 0,
    resultSlot: 0,
    exception: null,
  };
  const runningThread = { ...entryThread, state: 'running', pc: 4, line: 2 };

  return {
    traceFormat: 'gtts-trace-v1',
    harnessVersion: 'g4-selftest-1',
    engine,
    adhoc_vm: adhocVm,
    module: { path: 'extracted/vol/projects/gt5m/boot/boot.adc', sha256: SHA },
    entry: { frame: 'root', name: 'test_entry' },
    inputs: {
      args: [int(42), str('hello'), bool(true)],
      nativeFixture: 'tests/gtts/diff/fixtures/native_basic.json',
      nativeFixtureSha256: SHA,
    },
    events: [
      {
        seq: 0,
        kind: 'state',
        boundary: 'entry',
        thread: entryThread,
        frames: [
          {
            frameId: 'f0',
            name: 'root',
            pc: 0,
            basePc: 0,
            resultSlot: 0,
            stack: [int(1), ref('o1')],
            locals: [ref('o1')],
            captured: [],
            scope: [ref('o2')],
          },
        ],
        roots: { globals: ref('o3'), thread: ref('o1'), stacks: [ref('o1'), ref('o2')] },
        objects: { o1, o2, o3, o4, o5 },
        nativeCalls: [],
        error: null,
      },
      {
        seq: 1,
        kind: 'boundary',
        boundary: 'native_return',
        thread: runningThread,
        frames: [
          {
            frameId: 'f0',
            name: 'root',
            pc: 4,
            basePc: 0,
            resultSlot: 0,
            stack: [int(2), ref('o1')],
            locals: [ref('o1')],
            captured: [],
            scope: [ref('o2')],
          },
        ],
        roots: { globals: ref('o3'), thread: ref('o1'), stacks: [ref('o1'), ref('o2')] },
        objects: {
          o1: { type: 'array', items: [int(2), str('a')] },
          o2,
          o3,
          o4,
          o5,
        },
        nativeCalls: [
          {
            id: '0x3838e8',
            fn: 'TestNative',
            argc: 2,
            args: [ref('o1'), str('a')],
            out: int(7),
            ret: int(7),
            mutated: [{ path: 'arg0.items[0]', value: int(2) }],
            framePointer: false,
            nested: false,
            error: null,
          },
          {
            id: '0x3838ec',
            fn: 'TestNative2',
            argc: 1,
            args: [int(2)],
            out: nil(),
            ret: nil(),
            mutated: [],
            framePointer: false,
            nested: false,
            error: null,
          },
        ],
        error: null,
      },
      {
        seq: 2,
        kind: 'state',
        boundary: 'frame_boundary',
        thread: runningThread,
        frames: [
          {
            frameId: 'f0',
            name: 'root',
            pc: 12,
            basePc: 0,
            resultSlot: 0,
            stack: [int(9)],
            locals: [ref('o1')],
            captured: [],
            scope: [ref('o2'), ref('o5')],
          },
          {
            frameId: 'f1',
            name: 'inner',
            pc: 5,
            basePc: 3,
            resultSlot: 1,
            stack: [int(9)],
            locals: [ref('o1')],
            captured: [ref('o1')],
            scope: [ref('o5')],
          },
        ],
        roots: { globals: ref('o3'), thread: ref('o1'), stacks: [ref('o1'), ref('o2')] },
        objects: { o1, o2, o3, o4, o5 },
        nativeCalls: [],
        error: null,
      },
      {
        seq: 3,
        kind: 'exception',
        boundary: 'exception',
        thread: { ...runningThread, state: 'error', pc: 12, exception: ref('o4') },
        frames: [
          {
            frameId: 'f0',
            name: 'root',
            pc: 12,
            basePc: 0,
            resultSlot: 0,
            stack: [int(9)],
            locals: [ref('o1')],
            captured: [],
            scope: [ref('o2')],
          },
        ],
        roots: { globals: ref('o3'), thread: ref('o4'), stacks: [ref('o1')] },
        objects: { o1, o2, o3, o4, o5 },
        nativeCalls: [],
        error: {
          code: 'E_TYPE',
          message: 'bad',
          pc: 12,
          line: 3,
          frame: 'root',
          caught: true,
          catchPc: 40,
          threadId: 1,
        },
      },
      {
        seq: 4,
        kind: 'boundary',
        boundary: 'completion',
        thread: { ...runningThread, state: 'done', pc: 13, exception: null },
        frames: [],
        roots: { globals: ref('o3'), thread: weak('o4', false), stacks: [ref('o1'), ref('o2')] },
        objects: { o1, o2, o3, o4, o5 },
        nativeCalls: [],
        error: null,
      },
    ],
    result: { ok: true, value: int(42), error: null },
  };
}

const clone = (v) => JSON.parse(JSON.stringify(v));
const mutate = (name, clauses, fn) => ({ name, expected: { verdict: 'FAIL', clauses }, build: fn });

export const MUTANTS = [
  mutate('wrong_stack_value', ['stack_frame'], (t) => {
    t.events[1].frames[0].stack[0] = int(3);
  }),
  mutate('skipped_store_local', ['stack_frame'], (t) => {
    t.events[1].frames[0].locals = [int(0)];
  }),
  mutate('wrong_scope_chain', ['stack_frame'], (t) => {
    t.events[2].frames[0].scope.pop();
  }),
  mutate('wrong_frame_pc', ['stack_frame'], (t) => {
    t.events[2].frames[0].pc = 13;
  }),
  mutate('wrong_frame_result_slot', ['stack_frame'], (t) => {
    t.events[2].frames[1].resultSlot = 2;
  }),
  mutate('wrong_captured', ['stack_frame'], (t) => {
    t.events[2].frames[1].captured = [];
  }),
  mutate('wrong_roots', ['stack_frame'], (t) => {
    t.events[2].roots = { globals: ref('o2'), thread: ref('o1'), stacks: [] };
  }),
  mutate('wrong_numeric_bits', ['stack_frame'], (t) => {
    t.events[0].frames[0].stack[0] = num('int', '0x00000002');
  }),
  mutate('wrong_numeric_kind', ['stack_frame'], (t) => {
    t.events[0].frames[0].stack[0] = num('long', '0x0000000000000001');
  }),
  mutate('wrong_object_alias', ['objects_alias'], (t) => {
    // Same structural content, but the map entry now points at a distinct object.
    t.events[2].objects.o9 = { type: 'array', items: [int(1), str('a')] };
    t.events[2].objects.o2.entries[0].value = ref('o9');
    t.events[2].frames[0].scope[0] = ref('o2');
  }),
  mutate('wrong_object_field', ['objects_alias'], (t) => {
    t.events[1].objects.o3.fields.count = int(4);
  }),
  mutate('wrong_array_item', ['objects_alias'], (t) => {
    t.events[2].objects.o1.items[1] = str('b');
  }),
  mutate('wrong_map_value', ['objects_alias'], (t) => {
    t.events[2].objects.o2.entries[0].value = int(5);
  }),
  mutate('wrong_weak_liveness', ['objects_alias'], (t) => {
    t.events[4].roots.thread.live = true;
  }),
  mutate('extra_native_call', ['native_calls'], (t) => {
    t.events[1].nativeCalls.push({
      id: '0x3838f0',
      fn: 'ExtraNative',
      argc: 0,
      args: [],
      out: null,
      ret: null,
      mutated: [],
      framePointer: false,
      nested: false,
      error: null,
    });
  }),
  mutate('missing_native_call', ['native_calls'], (t) => {
    t.events[1].nativeCalls.pop();
  }),
  mutate('wrong_native_call_order', ['native_calls'], (t) => {
    t.events[1].nativeCalls.reverse();
  }),
  mutate('wrong_native_argument', ['native_calls'], (t) => {
    t.events[1].nativeCalls[0].args[1] = str('b');
  }),
  mutate('wrong_native_argc', ['native_calls'], (t) => {
    t.events[1].nativeCalls[0].argc = 3;
  }),
  mutate('wrong_native_return', ['native_calls'], (t) => {
    t.events[1].nativeCalls[0].ret = int(8);
  }),
  mutate('wrong_native_out', ['native_calls'], (t) => {
    t.events[1].nativeCalls[0].out = int(8);
  }),
  mutate('wrong_native_mutation', ['native_calls'], (t) => {
    t.events[1].nativeCalls[0].mutated[0].value = int(3);
  }),
  mutate('wrong_native_arg_alias', ['objects_alias'], (t) => {
    t.events[1].nativeCalls[0].args[0] = ref('o2');
  }),
  mutate('wrong_native_error', ['errors'], (t) => {
    t.events[1].nativeCalls[0].error = {
      code: 'E_NATIVE',
      message: 'failed',
      pc: 4,
      line: 2,
      frame: 'root',
      caught: false,
      catchPc: null,
      threadId: 1,
    };
  }),
  mutate('wrong_caught_flag', ['errors'], (t) => {
    t.events[3].error.caught = false;
  }),
  mutate('wrong_catch_pc', ['errors'], (t) => {
    t.events[3].error.catchPc = 41;
  }),
  mutate('wrong_error_pc', ['errors'], (t) => {
    t.events[3].error.pc = 13;
  }),
  mutate('wrong_error_class', ['errors'], (t) => {
    t.events[3].error.errorClass = 'eboot_assert_fault';
    t.events[3].error.assert = 'HValue';
  }),
  mutate('error_ignored', ['errors'], (t) => {
    t.events[3].error = null;
    t.events[3].thread.exception = null;
  }),
  mutate('wrong_exception_value', ['errors'], (t) => {
    t.events[3].thread.exception = ref('o1');
  }),
  mutate('wrong_thread_state', ['threads'], (t) => {
    t.events[2].thread.state = 'yield';
  }),
  mutate('wrong_thread_pc', ['threads'], (t) => {
    t.events[2].thread.pc = 20;
  }),
  mutate('wrong_thread_depth', ['threads'], (t) => {
    t.events[2].thread.callDepth = 1;
  }),
  mutate('wrong_result_value', ['result'], (t) => {
    t.result.value = int(43);
  }),
  mutate('wrong_result_ok', ['result'], (t) => {
    t.result.ok = false;
  }),
  mutate('wrong_result_error', ['errors'], (t) => {
    t.result.error = {
      code: 'E_RESULT',
      message: 'bad',
      pc: 13,
      line: 4,
      frame: 'root',
      caught: false,
      catchPc: null,
      threadId: 1,
    };
  }),
  mutate('missing_event', ['event_sequence'], (t) => {
    t.events.pop();
  }),
  mutate('extra_event', ['event_sequence'], (t) => {
    t.events.push(clone(t.events[4]));
  }),
  mutate('wrong_boundary_kind', ['event_sequence'], (t) => {
    t.events[2].boundary = 'yield';
  }),
  mutate('wrong_event_order', ['event_sequence'], (t) => {
    const e = t.events[2];
    t.events[2] = t.events[3];
    t.events[3] = e;
  }),
  mutate('wrong_module_hash', ['meta'], (t) => {
    t.module.sha256 = 'b'.repeat(64);
  }),
  mutate('wrong_input_args', ['meta'], (t) => {
    t.inputs.args[0] = int(43);
  }),
];

// A semantically identical trace with different object ids, key order, numeric hex
// casing/padding, mutation order, seq numbers, engine label and an unreachable node.
export function buildPassingVariant() {
  const t = clone(buildReferenceTrace('readable', 'readable'));
  const remap = { o1: 'o91', o2: 'o92', o3: 'o93', o4: 'o94', o5: 'o95', o9: 'o99' };
  const rewrite = (v) => {
    if (Array.isArray(v)) return v.map(rewrite);
    if (v && typeof v === 'object') {
      if (v.t === 'ref' || v.t === 'weak') {
        const out = { ...v, id: remap[v.id] || v.id };
        return out;
      }
      if (v.t === 'num') { const h = v.bits.slice(2).replace(/^0+/, '') || '0'; return { ...v, bits: '0x' + h }; }
      const out = {};
      for (const k of Object.keys(v).reverse()) out[k] = rewrite(v[k]);
      return out;
    }
    return v;
  };
  t.events = t.events.map((ev, i) => {
    const e2 = rewrite(ev);
    e2.seq = 100 + i;
    if (e2.objects) {
      const remapped = {};
      for (const k of Object.keys(e2.objects).reverse()) remapped[remap[k] || k] = e2.objects[k];
      // Downstream refs were rewritten by `rewrite` only on values; fix object ids now.
      remapped.unreachableExtra = { type: 'string', string: 'ignored' };
      e2.objects = remapped;
    }
    if (e2.nativeCalls) {
      for (const c of e2.nativeCalls) c.mutated = [...(c.mutated || [])].reverse();
    }
    if (e2.objects) {
      for (const node of Object.values(e2.objects)) {
        if (node.entries) node.entries.reverse();
      }
    }
    return e2;
  });
  // Rewrite refs inside objects too (they were not visited by event rewrite for nodes).
  for (const ev of t.events) {
    if (!ev.objects) continue;
    for (const node of Object.values(ev.objects)) {
      if (node.entries) for (const en of node.entries) en.value = rewrite(en.value);
      if (node.items) node.items = node.items.map(rewrite);
      if (node.fields) for (const k of Object.keys(node.fields)) node.fields[k] = rewrite(node.fields[k]);
    }
  }
  t.result = rewrite(t.result);
  return t;
}

export function buildSchemaBadTrace() {
  const t = clone(buildReferenceTrace());
  t.traceFormat = 'gtts-trace-v0';
  return t;
}
