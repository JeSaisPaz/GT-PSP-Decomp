/* GT PSP EBOOT 0x00327020 - store vtable 0x004d6690 then continue in 0x003270a8. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_00327020(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d6690);
    return c2_fwd_callee_003270a8(self);
}
