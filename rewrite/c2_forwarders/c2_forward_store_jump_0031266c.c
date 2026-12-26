/* GT PSP EBOOT 0x0031266c - store vtable 0x004d50b8 then continue in 0x0030d918. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_0031266c(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d50b8);
    return c2_fwd_callee_0030d918(self);
}
