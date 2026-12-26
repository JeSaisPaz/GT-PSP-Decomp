/* GT PSP EBOOT 0x004396e0 - reset vtable 0x004d29d8, run member destructor 0x002bc228, continue 0x00360654. */
#include "c2_destructors.h"

void c2_dtor_destroy_004396e0(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d29d8);
    c2_dtor_first_002bc228((void *)((u8 *)self + 0));
    c2_dtor_next_00360654(self);
}
