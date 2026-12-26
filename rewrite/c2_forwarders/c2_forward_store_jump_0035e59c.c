/* GT PSP EBOOT 0x0035e59c - store vtable 0x004d7fa8 then continue in 0x0035e58c. */
#include "c2_forwarders.h"

void c2_forward_store_jump_0035e59c(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d7fa8);
    c2_fwd_callee_0035e58c(self);
    return;
}
