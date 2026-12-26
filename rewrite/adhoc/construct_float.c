/* GT PSP EBOOT 0x00283708 - construct a float value object. */
#include "adhoc.h"

void gt_construct_float_00283708(GtAdhocFloatValue *self, float value)
{
    gt_hvalue_base_ctor(self);
    self->value_14 = value;
    GT_STORE_P(self->base.vtbl , &gt_value_float_vtable_004b7f20);
}
