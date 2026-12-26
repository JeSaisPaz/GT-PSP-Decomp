/* GT PSP EBOOT 0x00384b54 - store vtable 0x004b8d78 then continue in 0x0031a11c. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_00384b54(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004b8d78);
    return c2_fwd_callee_0031a11c(self);
}
