/* GT PSP EBOOT 0x00439714 - reset vtable 0x004d29c8, run member destructor 0x002bb8d0, continue 0x00360654. */
#include "c2_destructors.h"

void c2_dtor_destroy_00439714(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d29c8);
    c2_dtor_first_002bb8d0((void *)((u8 *)self + 0));
    c2_dtor_next_00360654(self);
}
