/* GT PSP EBOOT 0x002933bc - construct a bool value object. */
#include "adhoc.h"

void gt_construct_bool_002933bc(GtAdhocBoolValue *self, u8 value)
{
    gt_hvalue_base_ctor(self);
    self->value_14 = value;
    GT_STORE_P(self->base.vtbl , &gt_value_bool_vtable_004b8c00);
}
