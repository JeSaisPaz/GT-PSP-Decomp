/* GT PSP EBOOT 0x00257930 - release a weak reference */
#include "c1_core.h"

u32 core_refcount_00257930(GtCoreRefObject *self)
{
    u32 old = self->weak;
    self->weak = old - 1;
    if (old != 1)
        return 1;
    if (self == 0)
        return 1;
    return GT_LOAD_FN(GtFn_GtCoreRefVtbl_slot_04, GT_LOAD_P(const GtCoreRefVtbl, self->vtbl)->slot_04)(self);
}
