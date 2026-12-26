/* GT PSP EBOOT 0x002b7100 - store vtable 0x004d20c8 then continue in 0x002b875c. */
#include "c2_forwarders.h"

void c2_forward_store_jump_002b7100(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d20c8);
    c2_fwd_callee_002b875c(self);
    return;
}
