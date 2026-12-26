/* GT PSP EBOOT 0x004174a0 - reset vtable 0x004cde60, run member destructor 0x00324dc4, continue 0x00417490. */
#include "c2_destructors.h"

void *c2_dtor_destroy_member_004174a0(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004cde60);
    c2_dtor_first_00324dc4((void *)((u8 *)self + 272));
    return c2_dtor_next_00417490(self);
}
