/* GT PSP EBOOT 0x0043846c - store vtable 0x004d2360 then continue in 0x0032084c. */
#include "c2_forwarders.h"

void *c2_forward_store_jump_0043846c(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d2360);
    return c2_fwd_callee_0032084c(self);
}
