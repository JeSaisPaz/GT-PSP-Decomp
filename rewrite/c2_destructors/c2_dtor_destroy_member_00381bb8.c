/* GT PSP EBOOT 0x00381bb8 - reset vtable 0x004b2b88, run member destructor 0x00265d68, continue 0x002740b0. */
#include "c2_destructors.h"

u32 c2_dtor_destroy_member_00381bb8(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004b2b88);
    c2_dtor_first_00265d68((void *)((u8 *)self + 20));
    return c2_dtor_next_002740b0(self);
}
