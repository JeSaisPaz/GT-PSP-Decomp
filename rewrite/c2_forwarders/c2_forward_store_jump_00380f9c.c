/* GT PSP EBOOT 0x00380f9c - store vtable 0x004b2b58 then continue in 0x00380ec4. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_00380f9c(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004b2b58);
    return c2_fwd_callee_00380ec4(self);
}
