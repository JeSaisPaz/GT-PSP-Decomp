/* GT PSP EBOOT 0x002f70ac - store vtable 0x004d3798 then continue in 0x002f702c. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_002f70ac(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d3798);
    return c2_fwd_callee_002f702c(self);
}
