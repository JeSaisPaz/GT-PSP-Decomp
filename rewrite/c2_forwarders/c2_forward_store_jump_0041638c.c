/* GT PSP EBOOT 0x0041638c - store vtable 0x004cdd40 then continue in 0x0031a11c. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_0041638c(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004cdd40);
    return c2_fwd_callee_0031a11c(self);
}
