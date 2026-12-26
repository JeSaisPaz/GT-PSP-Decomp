/* GT PSP EBOOT 0x00450674 - store vtable 0x004d7088 then continue in 0x0036143c. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_00450674(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d7088);
    return c2_fwd_callee_0036143c(self);
}
