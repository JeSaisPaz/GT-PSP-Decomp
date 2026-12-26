/* GT PSP EBOOT 0x0027c36c - store vtable 0x004d0120 then continue in 0x00259638. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_0027c36c(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d0120);
    return c2_fwd_callee_00259638(self);
}
