/* GT PSP EBOOT 0x00439628 - store vtable 0x004d29d8 then continue in 0x002bc228. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_00439628(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d29d8);
    return c2_fwd_callee_002bc228(self);
}
