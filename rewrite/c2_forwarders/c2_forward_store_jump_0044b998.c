/* GT PSP EBOOT 0x0044b998 - store vtable 0x004d5428 then continue in 0x00360654. */
#include "c2_forwarders.h"

void c2_forward_store_jump_0044b998(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d5428);
    c2_fwd_callee_00360654(self);
    return;
}
