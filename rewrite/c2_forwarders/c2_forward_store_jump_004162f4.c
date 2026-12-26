/* GT PSP EBOOT 0x004162f4 - store vtable 0x004cddb8 then continue in 0x0031a11c. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_004162f4(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004cddb8);
    return c2_fwd_callee_0031a11c(self);
}
