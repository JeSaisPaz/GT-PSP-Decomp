/* GT PSP EBOOT 0x0031e540 - store vtable 0x004d5560 then continue in 0x0031e4bc. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_0031e540(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d5560);
    return c2_fwd_callee_0031e4bc(self);
}
