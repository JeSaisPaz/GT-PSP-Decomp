/* GT PSP EBOOT 0x0045676c - store vtable 0x004d7738 then continue in 0x00360fc4. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_0045676c(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d7738);
    return c2_fwd_callee_00360fc4(self);
}
