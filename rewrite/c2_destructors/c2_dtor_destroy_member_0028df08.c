/* GT PSP EBOOT 0x0028df08 - reset vtable 0x004d03d8, run member destructor 0x002579ec, continue 0x00259638. */
#include "c2_destructors.h"

u32 c2_dtor_destroy_member_0028df08(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d03d8);
    c2_dtor_first_002579ec((void *)((u8 *)self + 20));
    return c2_dtor_next_00259638(self);
}
