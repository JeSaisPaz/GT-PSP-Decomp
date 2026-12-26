/* GT PSP EBOOT 0x004165dc - store vtable 0x004cdd70 then continue in 0x0031a0ec. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_004165dc(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004cdd70);
    return c2_fwd_callee_0031a0ec(self);
}
