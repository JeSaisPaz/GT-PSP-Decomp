/* GT PSP EBOOT 0x00448920 - store vtable 0x004d3eb0 then continue in 0x0032770c. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_00448920(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d3eb0);
    return c2_fwd_callee_0032770c(self);
}
