/* GT PSP EBOOT 0x00384cc4 - store vtable 0x004b8d60 then continue in 0x0031a0ec. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_00384cc4(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004b8d60);
    return c2_fwd_callee_0031a0ec(self);
}
