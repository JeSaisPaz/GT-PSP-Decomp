/* GT PSP EBOOT 0x0030823c - store vtable 0x004d3b68 then continue in 0x003081d8. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_0030823c(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d3b68);
    return c2_fwd_callee_003081d8(self);
}
