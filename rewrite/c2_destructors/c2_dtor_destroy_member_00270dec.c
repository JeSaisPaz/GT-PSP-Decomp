/* GT PSP EBOOT 0x00270dec - reset vtable 0x004cfa58, run member destructor 0x002579ec, continue 0x0027c36c. */
#include "c2_destructors.h"

u32 c2_dtor_destroy_member_00270dec(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004cfa58);
    c2_dtor_first_002579ec((void *)((u8 *)self + 20));
    return c2_dtor_next_0027c36c(self);
}
