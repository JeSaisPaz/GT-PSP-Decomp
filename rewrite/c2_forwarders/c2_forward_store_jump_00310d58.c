/* GT PSP EBOOT 0x00310d58 - store vtable 0x004d4fa0 then continue in 0x0031266c. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_00310d58(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d4fa0);
    return c2_fwd_callee_0031266c(self);
}
