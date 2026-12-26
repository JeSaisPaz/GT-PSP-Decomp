/* GT PSP EBOOT 0x004551c8 - store vtable 0x004d78c8 then continue in 0x0035ca30. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_004551c8(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d78c8);
    return c2_fwd_callee_0035ca30(self);
}
