/* GT PSP EBOOT 0x00419b0c - reset vtable 0x004cdf48, run member destructor 0x002579ec, continue 0x00257b5c. */
#include "c2_destructors.h"

void c2_dtor_destroy_member_00419b0c(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004cdf48);
    c2_dtor_first_002579ec((void *)((u8 *)self + 12));
    c2_dtor_next_00257b5c(self);
}
