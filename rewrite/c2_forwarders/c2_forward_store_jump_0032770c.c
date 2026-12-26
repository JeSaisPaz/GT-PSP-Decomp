/* GT PSP EBOOT 0x0032770c - store vtable 0x004d66f0 then continue in 0x003276f4. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_0032770c(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d66f0);
    return c2_fwd_callee_003276f4(self);
}
