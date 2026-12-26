/* GT PSP EBOOT 0x0026e308 - store vtable 0x004c9618 then continue in 0x002740b0. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_0026e308(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004c9618);
    return c2_fwd_callee_002740b0(self);
}
