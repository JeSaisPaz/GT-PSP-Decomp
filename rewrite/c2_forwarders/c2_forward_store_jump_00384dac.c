/* GT PSP EBOOT 0x00384dac - store vtable 0x004b8d48 then continue in 0x00384cc4. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_00384dac(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004b8d48);
    return c2_fwd_callee_00384cc4(self);
}
