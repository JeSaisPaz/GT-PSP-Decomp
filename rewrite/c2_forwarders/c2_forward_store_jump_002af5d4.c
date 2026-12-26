/* GT PSP EBOOT 0x002af5d4 - store vtable 0x004d1768 then continue in 0x0029a848. */
#include "c2_forwarders.h"

void c2_forward_store_jump_002af5d4(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d1768);
    c2_fwd_callee_0029a848(self);
    return;
}
