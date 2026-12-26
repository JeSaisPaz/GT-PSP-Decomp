/* GT PSP EBOOT 0x00439fcc - store vtable 0x004d2d20 then continue in 0x00439f78. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_00439fcc(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d2d20);
    return c2_fwd_callee_00439f78(self);
}
