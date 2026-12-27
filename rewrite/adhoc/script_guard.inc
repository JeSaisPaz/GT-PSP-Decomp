/* Runs a mod's function so that an error in it ends that call only (native build; part of vm_call_code.c).
 *
 * The host's loader (runtime/mod/script_mods.cpp) marks the code of mods: its source name starts with byte 1
 * and a character, '0' for the first mod, '1' for the second and on: the mods' bits here count from it.
 * Byte 2 marks the function that calls a mod's main(). adhoc_call_code hands every call of such code to
 * script_call, which runs it to its end in a loop of its own. An error jumps back to there; the script's frames
 * are taken down the way a return does it, and the call answers nil. The mod's code does not run again.
 *
 * What a game function held when its assertion failed stays held (the thread's count is put right): in practice
 * nothing, as they check their arguments first. */
#include "../include/gt_script.h"

/* Four to five seconds of the game's time (1.4 us an instruction, most of it the allocator's locks). */
#define SCRIPT_STEPS 3000000u
#define SCRIPT_DEPTH 1000u          /* script calls inside one call of a mod's function */
#define SCRIPT_TEXT 0x40000u        /* characters of one text */
#define SCRIPT_MEMORY 0x4000000u    /* bytes one call may add, when a third of what is free is not less */

struct GtScriptGuard {
    void *jump[5];
    struct GtScriptGuard *outer;
    GtAdhocThread *f;
    u32 index;         /* the control stack's height below the mod's frame */
    u32 steps;
    u32 refs;          /* strong references to f before the current instruction */
    u32 memory;        /* free bytes at the first look, 0 before it */
    const char *words; /* an error of gt_script_late, reported and waiting for the instruction's end */
};

struct GtScriptGuard *gt_script_guards;
u32 gt_script_mods;
u32 gt_script_mods_off[2]; /* bit: mod; the host sets them, too */
#define SCRIPT_BIT(source) ((u32)(u8)((source)[1] - '0') & 63u)
#define SCRIPT_OFF(source) (gt_script_mods_off[SCRIPT_BIT(source) >> 5] >> (SCRIPT_BIT(source) & 31u) & 1u)

void gt_native_script_fault(const char *source, u32 line, const char *words, const char *name);
void gt_native_script_number(char *text, u32 size, double value, u32 single);
u32 sceKernelTotalFreeMemSize(void);
extern const GtAdhocValueVtbl gen_tbl_004b3328; /* of a text */

static const char *code_source(GtAdhocCode *code)
{
    GtAdhocInst *inst = code != 0 ? GT_LOAD_P(GtAdhocInst, code->inst) : 0;

    return inst != 0 ? GT_LOAD_P(const char, inst->source) : "";
}

static struct GtScriptGuard *script_guard(GtAdhocThread *f)
{
    struct GtScriptGuard *g = gt_script_guards;

    while (g != 0 && g->f != f)
        g = g->outer;
    return g;
}

/* The mod's call that the running guest thread is in: of its script thread, or of one that waits for it. */
static struct GtScriptGuard *script_running(void)
{
    GtAdhocThread *f = GT_LOAD_P(GtAdhocThread, *(GT_PTR32(void) *)gt_thread_shared_258b28());
    struct GtScriptGuard *g = 0;

    while (f != 0 && (g = script_guard(f)) == 0)
        f = GT_LOAD_P(GtAdhocThread, f->field_1c);
    return g;
}

int gt_script_number(char *text, u32 size, double value, int single)
{
    if (gt_script_guards == 0 || script_running() == 0)
        return 0;
    gt_native_script_number(text, size, value, single);
    return 1;
}

/* Reports the error at the mod's innermost line and switches the mod off. */
static void script_report(struct GtScriptGuard *g, const char *words, const char *name)
{
    GtAdhocThread *f = g->f;
    GT_PTR32(GtAdhocControlEntry) *entry = GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_end);
    const char *source = code_source(GT_LOAD_P(GtAdhocCode, f->code));
    u32 line = f->line;

    while (source[0] != 1) { /* a gtts function: the line that called it */
        if (source[0] == 2)
            return; /* no main(): the error that left the mod without one is reported */
        GtAdhocCallFrame *call = (GtAdhocCallFrame *)(void *)GT_LOAD_P(GtAdhocControlEntry, *--entry);

        if (GT_LOAD_P(const GtAdhocFrameEntryVtbl, call->vtbl) != &gt_frame_vtbl_004cf6c0)
            continue;
        source = code_source(GT_LOAD_P(GtAdhocCode, call->code));
        line = call->line;
    }
    if (SCRIPT_OFF(source) == 0)
        gt_native_script_fault(source, line, words, name);
    gt_script_mods_off[SCRIPT_BIT(source) >> 5] |= 1u << (SCRIPT_BIT(source) & 31u);
}

/* What the instruction was about to do, for the log: %s is `name`. */
static const char *script_words(GtAdhocThread *f, const char **name)
{
    GtAdhocInstr *instr = GT_LOAD_P(GtAdhocInstr, *(GT_LOAD_P(GT_PTR32(GtAdhocInstr), f->pc) - 1));
    GtAdhocValueStack *stack = GT_LOAD_P(GtAdhocValueStack, f->stack);
    GT_PTR32(GtAdhocObject) *top = GT_LOAD_P(GT_PTR32(GtAdhocObject), stack->items) + (s32)stack->top;
    const u32 op = instr->opcode_line & 0xffu;

    if (op == 0x03 || op == 0x25 || op == 0x24 || op == 0x26) {
        const GtAdhocSymbolVec *names = (const GtAdhocSymbolVec *)(const void *)&instr->operands[0];

        *name = GT_LOAD_P(const char, GT_LOAD_P(GtAdhocSymbol, GT_LOAD_P(GT_PTR32(GtAdhocSymbol), names->end)[-1])->text);
        if (op == 0x24 || op == 0x26)
            return "uses %s, which does not exist";
        return (op == 0x03 ? top[0] : top[-1]) == 0 ? "takes the member %s of nil" : "takes the member %s of a value that has none";
    }
    switch (op) {
    case 0x06: /* the call has taken the arguments off the stack */
        return top[0] == 0 ? "calls nil" : "gives a function of the game nil or a value of the wrong type";
    case 0x0e: case 0x0f: case 0x3f: case 0x40:
        return "takes nil for true or false";
    case 0x3d: case 0x3e:
        return "takes an element of nil, or uses nil as an index";
    default:
        return "uses nil, or a value of the wrong type";
    }
}

/* Leaves everything that runs above the guard's frame. */
static void script_leave(struct GtScriptGuard *g)
{
    GT_PTR32(void) *running = (GT_PTR32(void) *)gt_thread_shared_258b28();
    GtAdhocThread *f = GT_LOAD_P(GtAdhocThread, *running);

    while (f != g->f) { /* script threads that game functions started for the call */
        GtAdhocThread *waiting = GT_LOAD_P(GtAdhocThread, f->field_1c);

        gt_obj_release_weak(waiting);
        GT_STORE_P(f->field_1c, 0);
        f = waiting;
    }
    GT_STORE_P(*running, f);
    f->strong_refs = g->refs;
    __builtin_longjmp(g->jump, 1);
}

void gt_script_assert(void)
{
    struct GtScriptGuard *g = gt_script_guards != 0 ? script_running() : 0;
    const char *name = "";

    if (g == 0) {
        GtAdhocThread *f = gt_script_mods != 0 ? GT_LOAD_P(GtAdhocThread, *(GT_PTR32(void) *)gt_thread_shared_258b28()) : 0;

        /* In the library or a script of the game, which goes on into a null object: the log at least says where. */
        if (f != 0 && f->pc != 0) {
            const char *words = script_words(f, &name);

            gt_native_script_fault(code_source(GT_LOAD_P(GtAdhocCode, f->code)), f->line, words, name);
        }
        return;
    }
    if (g->words == 0) {
        const char *words = script_words(g->f, &name);

        script_report(g, words, name);
    }
    script_leave(g);
}

u32 gt_script_late(const char *words)
{
    struct GtScriptGuard *g = script_running();

    if (g == 0)
        return 0;
    if (g->words == 0) {
        script_report(g, words, "");
        g->words = words;
    }
    return 1;
}

/* Before each instruction while a mod's function runs. */
void gt_script_step(void *thread)
{
    GtAdhocThread *f = thread;
    struct GtScriptGuard *g = script_guard(f);
    GtAdhocValueStack *stack;
    GtAdhocObject *top = 0;
    const char *words = 0;
    u32 look;

    if (g == 0)
        return;
    g->refs = f->strong_refs;
    look = (++g->steps & 1023u) == 0;
    stack = GT_LOAD_P(GtAdhocValueStack, f->stack);
    if ((s32)stack->top > 0)
        top = GT_LOAD_P(GtAdhocObject, GT_LOAD_P(GT_PTR32(GtAdhocObject), stack->items)[stack->top - 1]);
    if (top != 0 && GT_LOAD_P(const GtAdhocValueVtbl, top->vtbl) == &gen_tbl_004b3328) {
        const u32 length = GT_STRING_LEN(GT_LOAD_P(const char, ((GtAdhocValue *)(void *)top)->value_14));

        look |= length > 0x1000u;
        if (length > SCRIPT_TEXT)
            words = "makes a text that is too long";
    }
    if (g->steps > SCRIPT_STEPS)
        words = "runs without end";
    if (look != 0 && words == 0) {
        const u32 memory = sceKernelTotalFreeMemSize();

        if (g->memory == 0)
            g->memory = memory;
        if (memory < g->memory - g->memory / 3u || memory + SCRIPT_MEMORY < g->memory)
            words = "takes too much memory";
    }
    if (words != 0 && g->words == 0)
        script_report(g, words, "");
    if (words != 0 || g->words != 0)
        script_leave(g);
}

/* Objects that lost their last reference with little stack left: their release waits here. */
typedef struct Unreleased {
    struct Unreleased *next;
    GtAdhocObject *object;
} Unreleased;
static Unreleased *unreleased;

void gt_script_release(void *object)
{
    Unreleased *item;
    u8 here;

    if (gt_stack_left(&here) < 0x6000u) {
        item = gt_alloc(sizeof *item, 4);
        item->object = object;
        item->next = unreleased;
        unreleased = item;
        return;
    }
    for (;;) {
        GtAdhocObject *o = object;

        GT_LOAD_FN(GtFn_GtAdhocValueVtbl_dispose, GT_LOAD_P(const GtAdhocValueVtbl, o->vtbl)->dispose)(o);
        gt_obj_release_weak(o);
        if (unreleased == 0 || gt_stack_left(&here) < 0xc000u)
            return;
        item = unreleased;
        unreleased = item->next;
        object = item->object;
        gt_free_257c54(item, sizeof *item, 4);
    }
}

/* Whether `code` is a mod's that is switched off: it answers nil without running. */
static u32 script_skips(GtAdhocThread *f, GtAdhocCode *code)
{
    const char *source = code_source(code);

    if (source[0] != 1 || SCRIPT_OFF(source) == 0 || script_guard(f) != 0)
        return 0;
    adhoc_stack_push(f, &gt_holder_null_004f2ed8);
    if (f->control_end != f->control_begin)
        return 1;
    adhoc_frame_set_state(f, 1);
    return 1;
}

/* Runs the frame adhoc_call_code has just put at `index`, when it is a mod's and the thread is in no mod's yet. */
static void script_call(GtAdhocThread *f, GtAdhocInst *inst, u32 index)
{
    struct GtScriptGuard guard;
    struct GtScriptGuard **at;
    GT_PTR32(void) *running;
    u32 before;

    if ((u8)(GT_LOAD_P(const char, inst->source)[0] - 1) > 1u)
        return;
    if (gt_script_guards != 0 && script_guard(f) != 0) {
        if (index - script_guard(f)->index > SCRIPT_DEPTH)
            gt_script_late("calls itself too deeply");
        return;
    }
    guard.f = f;
    guard.index = index;
    guard.steps = 0;
    guard.refs = f->strong_refs;
    guard.memory = 0;
    guard.words = 0;
    guard.outer = gt_script_guards;
    gt_script_mods = 1;
    running = (GT_PTR32(void) *)gt_thread_shared_258b28();
    before = *running;
    gt_script_guards = &guard;
    GT_STORE_P(*running, f); /* a new script thread gets its first frame before adhoc_thread_run says so */
    if (__builtin_setjmp(guard.jump) == 0) {
        if (adhoc_vm_step(f, index) == 2 && guard.words == 0)
            gt_script_late("waits, which a mod's function may not");
    }
    for (at = &gt_script_guards; *at != &guard; at = &(*at)->outer) {
    }
    *at = guard.outer;
    *running = before;
    if ((u32)(GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_end) - GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_begin)) > index) {
        GtAdhocObject *nil GT_SLOT_INIT;

        do {
            GtAdhocControlEntry *entry = GT_LOAD_P(GtAdhocControlEntry, *(GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_end) - 1));

            GT_LOAD_FN(GtFn_GtAdhocFrameEntryVtbl_unwind, GT_LOAD_P(const GtAdhocFrameEntryVtbl, entry->vtbl)->unwind)(entry, f);
            GT_LOAD_FN(GtFn_GtAdhocFrameEntryVtbl_destroy, GT_LOAD_P(const GtAdhocFrameEntryVtbl, entry->vtbl)->destroy)(entry);
            GT_STORE_P(f->control_end, GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_end) - 1);
        } while ((u32)(GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_end) - GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_begin)) > index);
        nil = 0;
        gt_value_nil(&nil);
        gt_holder_assign(&f->result, nil);
        adhoc_stack_push(f, &nil);
        gt_holder_release(&nil);
        adhoc_frame_set_state(f, 1);
    }
    /* The caller goes on; a call without one answers with the state of its end. */
    if (index != 0)
        adhoc_frame_set_state(f, 3);
}
