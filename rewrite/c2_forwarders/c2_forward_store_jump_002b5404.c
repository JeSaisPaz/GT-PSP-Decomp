/* GT PSP EBOOT 0x002b5404 - store vtable 0x004d1f38 then continue in 0x002b53b4. */
#include "c2_forwarders.h"

void c2_forward_store_jump_002b5404(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d1f38);
    c2_fwd_callee_002b53b4(self);
    return;
}
