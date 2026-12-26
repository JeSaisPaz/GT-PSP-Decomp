/* GT PSP EBOOT 0x0041d048 - SYMBOL_CONST handler. */
#include "adhoc.h"

u32 adhoc_exec_symbol_const(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GtAdhocSymbolObject *obj;
    GtAdhocObject *value GT_SLOT_INIT;
    GtAdhocHolder slot GT_SLOT_INIT;

    obj = (GtAdhocSymbolObject *)gt_alloc(sizeof(GtAdhocSymbolObject), 4);
    gt_hvalue_base_ctor(obj);
    GT_STORE_P(obj->base.vtbl , &gt_value_vtable_004b2b88);
    gt_symbol_retain_copy(&obj->symbol, &instr->operands[0].sym);
    value = &obj->base;
    slot = 0;
    gt_holder_copy_thunk2(&slot, &value);
    adhoc_stack_push(f, &slot);
    return gt_holder_release(&slot);
}
