/* GT PSP EBOOT 0x00381010 - reset vtable 0x004b2b28, run member destructor 0x00380e74, continue 0x00360654. */
#include "c2_destructors.h"

void c2_dtor_destroy_00381010(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004b2b28);
    c2_dtor_first_00380e74((void *)((u8 *)self + 0));
    c2_dtor_next_00360654(self);
}
