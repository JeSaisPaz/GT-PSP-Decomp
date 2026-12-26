/* GT PSP EBOOT 0x002597a0 - construct a long (64-bit) value object. */
#include "adhoc.h"

void gt_construct_long_002597a0(GtAdhocLongValue *self, u64 value)
{
    gt_hvalue_base_ctor(self);
    self->lo_18 = (u32)value;
    self->hi_1c = (u32)(value >> 32);
    GT_STORE_P(self->base.vtbl , &gt_value_long_vtable_004b4688);
}
