/* GT PSP EBOOT 0x002f46dc - store vtable 0x004d3360 then continue in 0x002f2434. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_002f46dc(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d3360);
    return c2_fwd_callee_002f2434(self);
}
