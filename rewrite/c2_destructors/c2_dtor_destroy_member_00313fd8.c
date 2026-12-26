/* GT PSP EBOOT 0x00313fd8 - reset vtable 0x004d5270, run member destructor 0x00324be0, continue 0x00320da4. */
#include "c2_destructors.h"

u32 c2_dtor_destroy_member_00313fd8(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d5270);
    c2_dtor_first_00324be0((void *)((u8 *)self + 6188));
    return c2_dtor_next_00320da4(self);
}
