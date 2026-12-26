/* GT PSP EBOOT 0x002793cc - Module.clearStatic native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

u32 adhoc_module_clear_static(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self)
{
    GtAdhocObject *module GT_SLOT_INIT;

    (void)result;
    module = 0;
    adhoc_as_class_002783a4(&module, self);
    if (module == 0)
        gt_assert_fail(s_HModule_004ad360);
    gt_module_clear_statics_0027924c(module);
    return gt_holder_release(&module);
}
