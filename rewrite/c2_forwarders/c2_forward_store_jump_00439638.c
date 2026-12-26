/* GT PSP EBOOT 0x00439638 - store vtable 0x004d29c8 then continue in 0x002bb8d0. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_00439638(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d29c8);
    return c2_fwd_callee_002bb8d0(self);
}
