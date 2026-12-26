/* GT PSP EBOOT 0x002cc9ec - store vtable 0x004d2bf8 then continue in 0x002d014c. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_002cc9ec(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d2bf8);
    return c2_fwd_callee_002d014c(self);
}
