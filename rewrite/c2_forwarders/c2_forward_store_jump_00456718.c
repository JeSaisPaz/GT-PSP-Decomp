/* GT PSP EBOOT 0x00456718 - store vtable 0x004d7a48 then continue in 0x004565f4. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_00456718(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d7a48);
    return c2_fwd_callee_004565f4(self);
}
