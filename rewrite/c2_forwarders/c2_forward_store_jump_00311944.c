/* GT PSP EBOOT 0x00311944 - store vtable 0x004d5070 then continue in 0x0030823c. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_00311944(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d5070);
    return c2_fwd_callee_0030823c(self);
}
