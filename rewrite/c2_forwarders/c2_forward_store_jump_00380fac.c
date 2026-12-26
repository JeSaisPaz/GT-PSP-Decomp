/* GT PSP EBOOT 0x00380fac - store vtable 0x004b2b28 then continue in 0x00380e74. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_00380fac(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004b2b28);
    return c2_fwd_callee_00380e74(self);
}
