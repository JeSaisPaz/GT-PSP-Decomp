/* GT PSP EBOOT 0x002834d8 - reset vtable 0x004baf70, run member destructor 0x002579ec, continue 0x002740b0. */
#include "c2_destructors.h"

u32 c2_dtor_destroy_member_002834d8(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004baf70);
    c2_dtor_first_002579ec((void *)((u8 *)self + 20));
    return c2_dtor_next_002740b0(self);
}
