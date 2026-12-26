/* GT PSP EBOOT 0x00415db8 - store vtable 0x004cce30 then continue in 0x00415cdc. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_00415db8(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004cce30);
    return c2_fwd_callee_00415cdc(self);
}
