/* GT PSP EBOOT 0x00438274 - store vtable 0x004d20a8 then continue in 0x0032770c. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_00438274(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d20a8);
    return c2_fwd_callee_0032770c(self);
}
