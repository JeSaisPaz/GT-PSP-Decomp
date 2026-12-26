/* GT PSP EBOOT 0x0041f080 - MODULE_DEFINE handler. */
#include "adhoc.h"

u32 adhoc_exec_module_define(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GtAdhocObject *scope;
    GtAdhocObject *module GT_SLOT_INIT;
    GtAdhocObject *body GT_SLOT_INIT;
    GtAdhocObject *nil GT_SLOT_INIT;

    module = 0;
    gt_holder_init_nil_259438((GT_PTR32(GtAdhocObject) *) &module);
    body = 0;
    gt_holder_copy_thunk2(&body, &gt_holder_null_004f2ed8);
    scope = adhoc_frame_get_scope(f);
    gt_module_object_define(scope, (GT_PTR32(GtAdhocObject) *) &module,
                            (GtAdhocSymbolVec *)(void *)&instr->operands[0]);
    if (module == 0)
        gt_assert_fail(s_HValue_004ac28c);
    nil = 0;
    gt_holder_init_empty(&nil);
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_value_1c, GT_LOAD_P(const GtAdhocValueVtbl, module->vtbl)->value_1c)(module, &body, &nil);
    gt_holder_release(&nil);
    gt_frame_push_scope(f, body);
    gt_holder_release(&body);
    return gt_holder_release(&module);
}
