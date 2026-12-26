/* GT PSP EBOOT 0x00384c48 - store vtable 0x004b8d30 then continue in 0x00384b54. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_00384c48(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004b8d30);
    return c2_fwd_callee_00384b54(self);
}
