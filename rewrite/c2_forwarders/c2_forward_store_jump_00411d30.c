/* GT PSP EBOOT 0x00411d30 - store vtable 0x004cc4a0 then continue in 0x00320a0c. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_00411d30(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004cc4a0);
    return c2_fwd_callee_00320a0c(self);
}
