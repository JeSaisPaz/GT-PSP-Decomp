/* GT PSP EBOOT 0x00438c9c - reset vtable 0x004d2708, run member destructor 0x00320a0c, continue 0x00360654. */
#include "c2_destructors.h"

void c2_dtor_destroy_00438c9c(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d2708);
    c2_dtor_first_00320a0c((void *)((u8 *)self + 0));
    c2_dtor_next_00360654(self);
}
