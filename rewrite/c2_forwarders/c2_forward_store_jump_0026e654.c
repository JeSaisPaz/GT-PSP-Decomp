/* GT PSP EBOOT 0x0026e654 - store vtable 0x004cf990 then continue in 0x00259638. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_0026e654(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004cf990);
    return c2_fwd_callee_00259638(self);
}
