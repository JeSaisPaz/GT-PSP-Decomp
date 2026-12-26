/* GT PSP EBOOT 0x0031ed14 - store vtable 0x004d55c0 then continue in 0x0031d9c0. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_0031ed14(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d55c0);
    return c2_fwd_callee_0031d9c0(self);
}
