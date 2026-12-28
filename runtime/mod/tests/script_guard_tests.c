/* Errors in a mod's script end only the call (rewrite/adhoc/script_guard.inc): the game's own run loop and call
 * code, on objects made here, as the game's are on the disc. Every object lives in this program's low memory,
 * because the game keeps pointers in 32 bits. */
#include "../../../rewrite/adhoc/adhoc.h"
#include "../../../rewrite/include/gt_script.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int failures;
#define CHECK(x) ((x) ? (void)0 : (void)(++failures, fprintf(stderr, "FAIL line %d: %s\n", __LINE__, #x)))

/* ---- what the game has elsewhere ---- */
static __attribute__((aligned(16))) char pool[64 << 20];
static size_t used;
static int blocks;

void *gt_alloc(u32 size, u32 align)
{
    void *p = pool + used;

    (void)align;
    used += (size + 15u) & ~15u;
    if (used > sizeof pool)
        exit(3);
    memset(p, 0, size);
    ++blocks;
    return p;
}
void gt_free_257c54(void *p, u32 size, u32 align) { (void)p; (void)size; (void)align; --blocks; }

GT_PTR32(GtAdhocObject) gt_holder_null_004f2ed8;
char gt_adhoc_empty_rep_00570fd0[16];
const char s_HCode_004ac2f0[] = "HCode", s_HInst_004ac2a4[] = "HInst";
const GtAdhocValueVtbl gen_tbl_004b3328; /* a text */
u8 gt_debug_flag_004fb20c;
GT_PTR32(void) gt_vm_role_table_004fb278[4];
void gt_vm_role_0025fce8(void) {}
void gt_vm_role_0025fd90(void) {}
void gt_vm_role_0025fde4(void) {}
void gt_vm_role_0025fef4(void) {}

void gt_obj_retain(void *object) { ++((GtAdhocObject *)object)->strong_refs; }
void gt_obj_release_weak(void *object) { (void)object; }
u32 gt_holder_release(void *slot)
{
    GtAdhocObject *o = GT_LOAD_P(GtAdhocObject, *(u32 *)slot);

    if (o != 0 && --o->strong_refs == 0)
        gt_free_257c54(o, 0, 4);
    return 1;
}
void gt_holder_assign(void *slot, void *object)
{
    if (object != 0)
        gt_obj_retain(object);
    gt_holder_release(slot);
    GT_STORE_P(*(u32 *)slot, object);
}
void gt_value_nil(void *slot) { *(u32 *)slot = 0; }
void gt_module_member_spec(GT_PTR32(GtAdhocObject) *out, void *name, GT_PTR32(GtAdhocObject) *value, GT_PTR32(GtAdhocObject) *none)
{
    (void)name; (void)none;
    *out = 0;
    gt_holder_assign(out, GT_LOAD_P(GtAdhocObject, *value));
}
void gt_array_holder_new(GT_PTR32(GtAdhocObject) *out, u32 n) { (void)out; (void)n; exit(4); }
void gt_array_holder_new_empty(GT_PTR32(GtAdhocObject) *out) { (void)out; exit(4); }
void gt_vector_insert_ctrl(void *vector, void *at, void *value) { (void)vector; (void)at; (void)value; exit(5); }
GtAdhocValueStack *gt_vstack_new_26e818(u32 statics, u32 captured, u32 locals, u32 stack)
{
    const u32 n = statics + captured + locals + stack;
    GtAdhocValueStack *s = gt_alloc(sizeof *s + 4u * n, 4);

    GT_STORE_P(s->items, s + 1);
    s->capacity = n;
    s->local_base = statics + captured;
    s->stack_base = s->top = statics + captured + locals;
    return s;
}
void gt_vstack_push_0026e8a0(GtAdhocValueStack *s, void *slot)
{
    gt_holder_assign(&GT_LOAD_P(GT_PTR32(GtAdhocObject), s->items)[s->top++], GT_LOAD_P(GtAdhocObject, *(u32 *)slot));
}
static void stack_free(GtAdhocValueStack *s)
{
    u32 i;

    for (i = 0; i < s->capacity; ++i)
        gt_holder_release(&GT_LOAD_P(GT_PTR32(GtAdhocObject), s->items)[i]);
    gt_free_257c54(s, 0, 4);
}

static u32 frame_kind(GtAdhocControlEntry *e) { (void)e; return 0; }
static void frame_destroy(GtAdhocControlEntry *e) { gt_free_257c54(e, 0, 4); }
static void frame_unwind(GtAdhocControlEntry *e, GtAdhocThread *f)
{
    GtAdhocCallFrame *c = (GtAdhocCallFrame *)(void *)e;

    stack_free(GT_LOAD_P(GtAdhocValueStack, f->stack));
    f->base_pc = c->base_pc;
    --f->call_depth;
    f->stack = c->stack;
    f->pc = c->pc;
    gt_holder_release(&f->code);
    f->code = c->code;
    f->scope = c->scope;
    if (c->line != 0)
        f->line = c->line;
}
/* const in the game's header; main() fills it, as addresses in 32 bits are no constants. */
const GtAdhocFrameEntryVtbl gt_frame_vtbl_004cf6c0 __attribute__((section(".data")));

static GtAdhocThread *current;
static GT_PTR32(void) running;
void *gt_thread_shared_258b28(void) { return &running; }
u32 gt_native_script_memory(void) { return (u32)(sizeof pool - used); }

/* The game's assertion function (r4_empty_00257b7c.c): only a mod's call does not come back from it. */
static int asserted;
void gt_assert_fail(const char *what) { (void)what; gt_script_assert(); ++asserted; }

static int faults;
static u32 fault_line;
static char fault_text[200];
void gt_native_script_fault(const char *source, u32 line, const char *words, const char *name)
{
    ++faults;
    fault_line = line;
    snprintf(fault_text, sizeof fault_text, "%s|", source + 1);
    snprintf(fault_text + strlen(fault_text), sizeof fault_text - strlen(fault_text), words, name);
}

void gt_native_script_number(char *text, u32 size, double value, u32 single)
{
    (void)single;
    snprintf(text, size, "%g", value);
}

/* ---- scripts ---- */
enum { NIL, CALL, RETURN, JUMP, TEST, LATE, TAKE };
static u32 op_of(u32 what) { return what == CALL ? 0x06 : what == TEST ? 0x0f : 0x17; }

static void run_nil(GtAdhocInstr *i, GtAdhocThread *f) { (void)i; adhoc_stack_push(f, &gt_holder_null_004f2ed8); }
static void run_return(GtAdhocInstr *i, GtAdhocThread *f)
{
    (void)i;
    adhoc_frame_set_result(f, adhoc_stack_pop(f));
    adhoc_frame_set_state(f, 1);
}
static void run_jump(GtAdhocInstr *i, GtAdhocThread *f) { adhoc_jump(f, i->operands[0].u); }
static void run_call(GtAdhocInstr *i, GtAdhocThread *f) /* operand 0: the code, 0 for nil */
{
    ++f->strong_refs; /* h_call.c's holder of the thread */
    if (i->operands[0].u == 0)
        gt_assert_fail("HObject");
    else
        adhoc_call_code(f, &i->operands[0].code, &gt_holder_null_004f2ed8, 0, 0);
    --f->strong_refs;
}
static void run_test(GtAdhocInstr *i, GtAdhocThread *f)
{
    (void)i;
    if (*(u32 *)adhoc_stack_pop(f) == 0)
        gt_assert_fail("HObject");
}
static void run_late(GtAdhocInstr *i, GtAdhocThread *f)
{
    (void)i;
    if (GT_SCRIPT_FAIL(1, "reads past the end of a list"))
        adhoc_stack_push(f, &gt_holder_null_004f2ed8);
}

static void run_take(GtAdhocInstr *i, GtAdhocThread *f) { (void)i; (void)f; used += 0x2000u; } /* a list that grows */

static GtAdhocInstrVtbl vtbls[7];
static GtAdhocCode *script(const char *source, u32 count, const u32 (*ops)[2])
{
    GtAdhocCode *code = gt_alloc(sizeof *code, 4);
    GtAdhocInst *inst = gt_alloc(sizeof *inst, 4);
    GT_PTR32(GtAdhocInstr) *list = gt_alloc(4u * count, 4);
    u32 i;

    for (i = 0; i < count; ++i) {
        GtAdhocInstr *in = gt_alloc(sizeof *in, 4);

        GT_STORE_P(in->vtbl, &vtbls[ops[i][0]]);
        in->opcode_line = op_of(ops[i][0]) | (10u + i) << 8;
        in->operands[0].u = ops[i][1];
        GT_STORE_P(list[i], in);
    }
    GT_STORE_P(inst->instr_begin, list);
    GT_STORE_P(inst->source, source);
    inst->local_count = 1;
    inst->stack_size = 4;
    GT_STORE_P(code->inst, inst);
    code->strong_refs = 1;
    return code;
}

/* Runs `code` as the game does and checks that nothing of the call is left. */
static void run(GtAdhocCode *code, int want_faults)
{
    GtAdhocThread *f = current;
    const int before = blocks, old = faults;
    const u32 refs = f->strong_refs;
    u32 state;

    adhoc_call_code(f, (GT_PTR32(GtAdhocCode) *)&(GT_PTR32(GtAdhocCode)){gt_u32_from_ptr(code)}, &gt_holder_null_004f2ed8, 0, 0);
    state = adhoc_vm_step(f, 0);
    CHECK(state == 1);
    CHECK(*(u32 *)adhoc_stack_pop(f) == 0);
    CHECK(f->control_begin == f->control_end);
    CHECK(f->call_depth == 0);
    CHECK(f->strong_refs == refs);
    CHECK(GT_LOAD_P(GtAdhocCode, f->code) == 0 && code->strong_refs == 1);
    CHECK(blocks == before);
    CHECK(gt_script_guards == 0);
    CHECK(faults == old + want_faults);
}

int main(void)
{
    static const char mod0[] = "\1" "0Zero\2zero: a.ts", mod1[] = "\1" "1One\2one: b.ts", mod2[] = "\1" "2Two\2two: c.ts",
                      mod3[] = "\1" "3Three\2three: d.ts", mod4[] = "\1" "4Four\2four: e.ts", mod5[] = "\1" "5Five\2five: f.ts", library[] = "events.ts",
                      starter[] = "\2";
    static GT_PTR32(void) control[2000];
    static GtAdhocThread thread;
    GtAdhocFrameEntryVtbl *volatile frames = (GtAdhocFrameEntryVtbl *)&gt_frame_vtbl_004cf6c0;
    GtAdhocCode *code;
    int i;

    GT_STORE_P(frames->kind, frame_kind);
    GT_STORE_P(frames->destroy, frame_destroy);
    GT_STORE_P(frames->unwind, frame_unwind);
    GT_STORE_P(vtbls[NIL].execute, run_nil);
    GT_STORE_P(vtbls[CALL].execute, run_call);
    GT_STORE_P(vtbls[RETURN].execute, run_return);
    GT_STORE_P(vtbls[JUMP].execute, run_jump);
    GT_STORE_P(vtbls[TEST].execute, run_test);
    GT_STORE_P(vtbls[LATE].execute, run_late);
    GT_STORE_P(vtbls[TAKE].execute, run_take);
    current = &thread;
    thread.strong_refs = 1;
    GT_STORE_P(thread.stack, gt_vstack_new_26e818(0, 0, 0, 1));
    GT_STORE_P(thread.control_begin, control);
    GT_STORE_P(thread.control_end, control);
    GT_STORE_P(thread.control_cap, control + 2000);
    GT_STORE_P(running, &thread);

    /* An error of the game's own script passes through the assertion, as ever. */
    code = script("game.ad", 3, (const u32[][2]){{CALL, 0}, {NIL, 0}, {RETURN, 0}});
    run(code, 0);
    CHECK(asserted == 1);

    /* A mod whose function calls nil through a library function: named at the mod's own line. */
    {
        GtAdhocCode *bad = script(library, 3, (const u32[][2]){{CALL, 0}, {NIL, 0}, {RETURN, 0}});
        GtAdhocCode *mod = script(mod0, 4, (const u32[][2]){{NIL, 0}, {CALL, gt_u32_from_ptr(bad)}, {NIL, 0}, {RETURN, 0}});
        GtAdhocCode *well = script(mod1, 2, (const u32[][2]){{NIL, 0}, {RETURN, 0}});
        /* The library calls every mod's function in turn, and goes on after the bad one. */
        GtAdhocCode *send = script(library, 4, (const u32[][2]){{CALL, gt_u32_from_ptr(mod)}, {CALL, gt_u32_from_ptr(well)}, {NIL, 0}, {RETURN, 0}});

        run(send, 1);
        CHECK(asserted == 1);
        CHECK(strcmp(fault_text, "0Zero\2zero: a.ts|calls nil") == 0);
        CHECK(fault_line == 11);
        for (i = 0; i < 200; ++i)
            run(send, 0); /* the mod is off: its function does not run */
        CHECK(asserted == 1);
    }

    /* An error that lets the instruction end, and one in a condition. */
    run(script(mod1, 3, (const u32[][2]){{LATE, 0}, {NIL, 0}, {RETURN, 0}}), 1);
    CHECK(strcmp(fault_text, "1One\2one: b.ts|reads past the end of a list") == 0);
    CHECK(fault_line == 10);
    run(script(mod2, 4, (const u32[][2]){{NIL, 0}, {TEST, 0}, {NIL, 0}, {RETURN, 0}}), 1);
    CHECK(strstr(fault_text, "nil for true or false") != 0);

    /* Without end, and calling itself without end. */
    run(script(mod3, 1, (const u32[][2]){{JUMP, 0}}), 1);
    CHECK(strstr(fault_text, "runs without end") != 0);
    code = script(mod4, 1, (const u32[][2]){{CALL, 0}});
    GT_LOAD_P(GtAdhocInstr, GT_LOAD_P(GT_PTR32(GtAdhocInstr), GT_LOAD_P(GtAdhocInst, code->inst)->instr_begin)[0])->operands[0].u = gt_u32_from_ptr(code);
    run(code, 1);
    CHECK(strstr(fault_text, "calls itself too deeply") != 0);

    /* Taking memory without end: stopped while two thirds of what was free are left, less what one look misses. */
    {
        const size_t before = used;

        run(script(mod5, 2, (const u32[][2]){{TAKE, 0}, {JUMP, 0}}), 1);
        CHECK(strstr(fault_text, "takes too much memory") != 0);
        CHECK(used - before < sizeof pool / 2);
        used = before;
    }

    /* run.ts: a mod without a main() ends quietly. */
    run(script(starter, 3, (const u32[][2]){{CALL, 0}, {NIL, 0}, {RETURN, 0}}), 0);
    CHECK(asserted == 1);

    return failures != 0;
}
