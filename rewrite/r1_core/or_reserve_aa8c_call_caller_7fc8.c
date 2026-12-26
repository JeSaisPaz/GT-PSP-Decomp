/* GT PSP EBOOT 0x00007fc8 - initialise a reserve state: slot at +0x28, subobject +0x30, tail +0x208. */
#include "r1_core.h"

u32 or_reserve_aa8c_call_caller_7fc8(GtCoreReserveState *self, u32 value)
{
    u32 info;

    core_guard_00324dcc(self);
    info = core_lookup_001b94dc(value);
    core_slot_init_00007ec4(&self->slot_28, info);
    core_sub_clear_00065988(&self->field_30);
    self->field_204 = value;
    self->field_200 = 0u;
    return core_tail_00272aa0(&self->slot_208);
}
