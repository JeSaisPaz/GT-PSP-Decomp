/* GT PSP EBOOT 0x00416338 - store vtable 0x004cce18 then continue in 0x0031a11c. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_00416338(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004cce18);
    return c2_fwd_callee_0031a11c(self);
}
