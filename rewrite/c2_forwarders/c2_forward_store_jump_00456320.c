/* GT PSP EBOOT 0x00456320 - store vtable 0x004d79c8 then continue in 0x00358280. */
#include "c2_forwarders.h"

void c2_forward_store_jump_00456320(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d79c8);
    c2_fwd_callee_00358280(self);
    return;
}
