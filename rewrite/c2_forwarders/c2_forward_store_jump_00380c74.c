/* GT PSP EBOOT 0x00380c74 - store vtable 0x004b2b10 then continue in 0x0031a0ec. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_00380c74(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004b2b10);
    return c2_fwd_callee_0031a0ec(self);
}
