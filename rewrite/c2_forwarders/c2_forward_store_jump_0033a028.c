/* GT PSP EBOOT 0x0033a028 - store vtable 0x004d6960 then continue in 0x0033a154. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_0033a028(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d6960);
    return c2_fwd_callee_0033a154(self);
}
