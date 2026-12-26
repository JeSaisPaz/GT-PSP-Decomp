/* GT PSP EBOOT 0x0041f660 - METHOD_DEFINE handler. */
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

u32 adhoc_exec_method_define(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GtAdhocCode *src_code;
    GtAdhocCode *code;
    GtAdhocObject *code_obj GT_SLOT_INIT;
    GtAdhocObject *code_holder GT_SLOT_INIT;
    GtAdhocInst *inst;
    GtAdhocObject *scope;

    src_code = GT_LOAD_P(GtAdhocCode, instr->operands[1].code);
    if (src_code == 0)
        gt_assert_fail(s_HCode_004ac2f0);
    code = (GtAdhocCode *)gt_alloc(0x34, 4);
    adhoc_hcode_copy(code, src_code);
    code_obj = (GtAdhocObject *)code;
    code_holder = 0;
    gt_holder_copy_28c470(&code_holder, &code_obj);
    inst = GT_LOAD_P(GtAdhocInst, GT_LOAD_P(GtAdhocCode, f->code)->inst);
    if (inst == 0)
        gt_assert_fail(s_HInst_004ac2a4);
    if ((s32)inst->version >= 8) {
        code = (GtAdhocCode *)code_holder;
        copy_method_defaults(f, GT_LOAD_P(GtAdhocParam, code->captured_begin), GT_LOAD_P(GtAdhocParam, code->captured_end));
    }
    inst = GT_LOAD_P(GtAdhocInst, GT_LOAD_P(GtAdhocCode, f->code)->inst);
    if (inst == 0)
        gt_assert_fail(s_HInst_004ac2a4);
    if ((s32)inst->version > 6) {
        code = (GtAdhocCode *)code_holder;
        copy_method_defaults(f, GT_LOAD_P(GtAdhocParam, code->params_begin), GT_LOAD_P(GtAdhocParam, code->params_end));
    }
    scope = adhoc_frame_get_scope(f);
    adhoc_hcode_set_scope((GtAdhocCode *)code_holder, scope);
    gt_module_define_member(scope, &instr->operands[0].sym, (GT_PTR32(GtAdhocObject) *) &code_holder);
    return gt_holder_release(&code_holder);
}
