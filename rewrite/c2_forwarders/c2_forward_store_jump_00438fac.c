/* GT PSP EBOOT 0x00438fac - store vtable 0x004d2918 then continue in 0x0031a11c. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_00438fac(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d2918);
    return c2_fwd_callee_0031a11c(self);
}
