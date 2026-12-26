/* GT PSP EBOOT 0x00438d7c - store vtable 0x004d2870 then continue in 0x0032770c. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_00438d7c(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d2870);
    return c2_fwd_callee_0032770c(self);
}
