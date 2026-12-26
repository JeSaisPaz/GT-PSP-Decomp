/* GT PSP EBOOT 0x0043a128 - store vtable 0x004d2fa8 then continue in 0x0032770c. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_0043a128(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d2fa8);
    return c2_fwd_callee_0032770c(self);
}
