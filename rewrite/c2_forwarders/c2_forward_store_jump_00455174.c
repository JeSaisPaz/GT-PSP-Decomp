/* GT PSP EBOOT 0x00455174 - store vtable 0x004d7890 then continue in 0x0035cb64. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_00455174(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d7890);
    return c2_fwd_callee_0035cb64(self);
}
