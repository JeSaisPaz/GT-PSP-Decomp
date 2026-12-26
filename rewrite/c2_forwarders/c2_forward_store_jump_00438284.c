/* GT PSP EBOOT 0x00438284 - store vtable 0x004d2090 then continue in 0x004381e4. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_00438284(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d2090);
    return c2_fwd_callee_004381e4(self);
}
