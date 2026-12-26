/* GT PSP EBOOT 0x00333364 - store vtable 0x004d6898 then continue in 0x003322b8. */
#include "c2_forwarders.h"

void c2_forward_store_jump_00333364(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d6898);
    c2_fwd_callee_003322b8(self);
    return;
}
