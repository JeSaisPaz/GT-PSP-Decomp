/* GT PSP EBOOT 0x00455720 - store vtable 0x004d7930 then continue in 0x0035cedc. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_00455720(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d7930);
    return c2_fwd_callee_0035cedc(self);
}
