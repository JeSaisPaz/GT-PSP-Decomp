/* GT PSP EBOOT 0x004382c8 - reset vtable 0x004d2090, run member destructor 0x004381e4, continue 0x00360654. */
#include "c2_destructors.h"

void c2_dtor_destroy_004382c8(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d2090);
    c2_dtor_first_004381e4((void *)((u8 *)self + 0));
    c2_dtor_next_00360654(self);
}
