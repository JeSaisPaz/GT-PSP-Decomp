/* GT PSP EBOOT 0x0031b8b0 - reset vtable 0x004d5488, run member destructor 0x00324dc4, continue 0x0031bd74. */
#include "c2_destructors.h"

void *c2_dtor_destroy_member_0031b8b0(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d5488);
    c2_dtor_first_00324dc4((void *)((u8 *)self + 12));
    return c2_dtor_next_0031bd74(self);
}
