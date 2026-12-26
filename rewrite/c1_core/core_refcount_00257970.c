/* GT PSP EBOOT 0x00257970 - release a strong reference */
#include "c1_core.h"

u32 core_refcount_00257970(GtCoreRefObject *self)
{
    u32 old = self->strong;
    self->strong = old - 1;
    if (old != 1)
        return 1;
    GT_LOAD_FN(GtFn_GtCoreRefVtbl_slot_08, GT_LOAD_P(const GtCoreRefVtbl, self->vtbl)->slot_08)(self);
    return core_refcount_00257930(self);
}
