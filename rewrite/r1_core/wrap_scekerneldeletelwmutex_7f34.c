/* GT PSP EBOOT 0x00007f34 - release the state's slots and finish with the base destructor. */
#include "r1_core.h"

u32 wrap_scekerneldeletelwmutex_7f34(GtCoreReserveState *self)
{
    core_release_slot_002579ec(&self->slot_208);
    core_destroy_000657e8(self->field_30);
    core_destroy_slot_00007ee8(&self->slot_28);
    return core_guard_00324dc4(self);
}
