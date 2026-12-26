/* GT PSP EBOOT 0x00456938 - store vtable 0x004d7a68 then continue in 0x003608fc. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_00456938(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d7a68);
    return c2_fwd_callee_003608fc(self);
}
