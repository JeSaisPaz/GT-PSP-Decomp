/* GT PSP EBOOT 0x003d7080 - store vtable 0x004c16a8 then continue in 0x003d6fa4. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_003d7080(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004c16a8);
    return c2_fwd_callee_003d6fa4(self);
}
