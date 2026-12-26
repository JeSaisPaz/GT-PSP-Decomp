/* GT PSP EBOOT 0x00323fec - store vtable 0x004d5678 then continue in 0x00323270. */
#include "c2_forwarders.h"

u32 c2_forward_store_jump_00323fec(C2FwdObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d5678);
    return c2_fwd_callee_00323270(self);
}
