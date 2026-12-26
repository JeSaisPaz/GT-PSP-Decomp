/* GT PSP EBOOT 0x00381c38 - reset vtable 0x004b2ed0, run member destructor 0x002579ec, continue 0x002740b0. */
#include "c2_destructors.h"

u32 c2_dtor_destroy_member_00381c38(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004b2ed0);
    c2_dtor_first_002579ec((void *)((u8 *)self + 20));
    return c2_dtor_next_002740b0(self);
}
