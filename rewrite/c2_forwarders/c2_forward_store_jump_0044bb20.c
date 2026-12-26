/* GT PSP EBOOT 0x0044bb20 - store vtable 0x004d55b0 then continue in 0x00320a0c. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_0044bb20(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d55b0);
    return c2_fwd_callee_00320a0c(self);
}
