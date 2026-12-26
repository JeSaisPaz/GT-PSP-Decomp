/* GT PSP EBOOT 0x0041fb9c - METHOD_CONST handler. */
#include "adhoc.h"

static __inline__ void copy_method_defaults(GtAdhocThread *f, GtAdhocParam *begin,
                                            GtAdhocParam *end)
{
    u32 count;
    u32 i;
    GT_PTR32(GtAdhocObject) *slots;

    count = (u32)((u8 *)end - (u8 *)begin) / 12U;
    slots = (GT_PTR32(GtAdhocObject) *)adhoc_stack_peek(f, count);
    for (i = 0; i < count; i++) {
        if (&begin[i].value != (void *)&slots[i])
            gt_holder_assign(&begin[i].value, GT_LOAD_P(GtAdhocObject, slots[i]));
    }
}

u32 adhoc_exec_method_const(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GtAdhocCode *src_code;
    GtAdhocCode *code;
    GtAdhocObject *code_obj GT_SLOT_INIT;
    GtAdhocObject *code_holder GT_SLOT_INIT;
    GtAdhocObject *tmp GT_SLOT_INIT;
    GtAdhocSymbol *name0 GT_SLOT_INIT;
    GtAdhocSymbol *name1 GT_SLOT_INIT;
    GtAdhocObject *expr GT_SLOT_INIT;
    GtAdhocObject *base GT_SLOT_INIT;
    GtAdhocObject *obj;
    GtAdhocObject *holder GT_SLOT_INIT;
    GtAdhocObject *scope;

    src_code = GT_LOAD_P(GtAdhocCode, instr->operands[0].code);
    if (src_code == 0)
        gt_assert_fail(s_HCode_004ac2f0);
    code = (GtAdhocCode *)gt_alloc(0x34, 4);
    adhoc_hcode_copy(code, src_code);
    code_obj = (GtAdhocObject *)code;
    code_holder = 0;
    gt_holder_copy_28c470(&code_holder, &code_obj);
    copy_method_defaults(f, GT_LOAD_P(GtAdhocParam, code->captured_begin), GT_LOAD_P(GtAdhocParam, code->captured_end));
    copy_method_defaults(f, GT_LOAD_P(GtAdhocParam, code->params_begin), GT_LOAD_P(GtAdhocParam, code->params_end));
    scope = adhoc_frame_get_scope(f);
    adhoc_hcode_set_scope(code, scope);
    name0 = 0;
    gt_symbol_retain_copy(&name0, &gt_global_symbol_004f2fe8);
    base = 0;
    gt_holder_init_empty(&base);
    name1 = 0;
    gt_symbol_retain_copy(&name1, &name0);
    expr = 0;
    gt_hvalue_new_holder((GT_PTR32(GtAdhocObject) *) &expr, (GT_PTR32(GtAdhocSymbol) *) &name1, (GT_PTR32(GtAdhocObject) *) &code_holder);
    obj = (GtAdhocObject *)gt_alloc(0x1c, 4);
    gt_method_object_ctor(obj, (GT_PTR32(GtAdhocObject) *) &base, (GT_PTR32(GtAdhocObject) *) &expr);
    tmp = obj;
    holder = 0;
    gt_holder_copy_thunk2(&holder, &tmp);
    gt_holder_release(&expr);
    gt_symbol_release_slot(&name1);
    adhoc_stack_push(f, &holder);
    gt_holder_release(&holder);
    gt_holder_release(&base);
    gt_symbol_release_slot(&name0);
    return gt_holder_release(&code_holder);
}
