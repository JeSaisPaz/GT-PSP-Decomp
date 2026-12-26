/* GT PSP EBOOT 0x002776f0 - reset vtable 0x004d00c8, run member destructor 0x002579ec, continue 0x00259638. */
#include "c2_destructors.h"

u32 c2_dtor_destroy_member_002776f0(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d00c8);
    c2_dtor_first_002579ec((void *)((u8 *)self + 20));
    return c2_dtor_next_00259638(self);
}
