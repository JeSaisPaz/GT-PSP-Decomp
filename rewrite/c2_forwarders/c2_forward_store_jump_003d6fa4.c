/* GT PSP EBOOT 0x003d6fa4 - store vtable 0x004c16c0 then continue in 0x0031a0ec. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_003d6fa4(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004c16c0);
    return c2_fwd_callee_0031a0ec(self);
}
