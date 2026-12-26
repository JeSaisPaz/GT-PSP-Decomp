/* GT PSP EBOOT 0x0041f038 - MODULE_CONSTRUCTOR handler. */
#include "adhoc.h"

u32 adhoc_exec_module_constructor(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GT_PTR32(GtAdhocObject) *slot;
    GtAdhocObject *module_value GT_SLOT_INIT;

    (void)instr;
    slot = (GT_PTR32(GtAdhocObject) *)adhoc_stack_pop(f);
    module_value = 0;
    gt_hmodule_value_new((GT_PTR32(GtAdhocObject) *) &module_value, slot);
    gt_frame_push_scope(f, module_value);
    return gt_holder_release(&module_value);
}
