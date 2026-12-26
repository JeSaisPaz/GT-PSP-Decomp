/* GT PSP EBOOT 0x0041639c - store vtable 0x004cddd0 then continue in 0x0041638c. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_0041639c(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004cddd0);
    return c2_fwd_callee_0041638c(self);
}
