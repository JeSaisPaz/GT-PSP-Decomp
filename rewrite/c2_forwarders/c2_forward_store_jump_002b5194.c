/* GT PSP EBOOT 0x002b5194 - store vtable 0x004d1f28 then continue in 0x002b53f4. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_002b5194(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d1f28);
    return c2_fwd_callee_002b53f4(self);
}
