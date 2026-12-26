/* GT PSP EBOOT 0x002814cc - construct an integer value object. */
#include "adhoc.h"

void gt_construct_int_002814cc(GtAdhocValue *self, u32 value)
{
    gt_hvalue_base_ctor(self);
    self->value_14 = value;
    GT_STORE_P(self->base.vtbl , &gt_value_int_vtable_004b4578);
}
