/* GT PSP EBOOT 0x00416348 - store vtable 0x004cdde8 then continue in 0x00416338. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_00416348(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004cdde8);
    return c2_fwd_callee_00416338(self);
}
