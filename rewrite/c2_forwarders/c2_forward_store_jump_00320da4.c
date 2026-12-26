/* GT PSP EBOOT 0x00320da4 - store vtable 0x004d5648 then continue in 0x00320d3c. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_00320da4(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d5648);
    return c2_fwd_callee_00320d3c(self);
}
