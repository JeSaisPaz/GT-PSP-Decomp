/* GT PSP EBOOT 0x002bc228 - store vtable 0x004d24a8 then continue in 0x0031b878. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_002bc228(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d24a8);
    return c2_fwd_callee_0031b878(self);
}
