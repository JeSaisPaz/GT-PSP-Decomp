/* GT PSP EBOOT 0x00380d5c - store vtable 0x004b2ac8 then continue in 0x00380c24. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_00380d5c(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004b2ac8);
    return c2_fwd_callee_00380c24(self);
}
