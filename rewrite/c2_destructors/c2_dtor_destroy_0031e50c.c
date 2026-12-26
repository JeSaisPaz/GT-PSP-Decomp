/* GT PSP EBOOT 0x0031e50c - reset vtable 0x004d5560, run member destructor 0x0031e4bc, continue 0x00360654. */
#include "c2_destructors.h"

void c2_dtor_destroy_0031e50c(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d5560);
    c2_dtor_first_0031e4bc((void *)((u8 *)self + 0));
    c2_dtor_next_00360654(self);
}
