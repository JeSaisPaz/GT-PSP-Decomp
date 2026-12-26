/* GT PSP EBOOT 0x00282d24 - store vtable 0x004d02b8 then continue in 0x00259638. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_00282d24(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d02b8);
    return c2_fwd_callee_00259638(self);
}
