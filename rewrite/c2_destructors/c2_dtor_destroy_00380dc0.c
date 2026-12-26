/* GT PSP EBOOT 0x00380dc0 - reset vtable 0x004b2ac8, run member destructor 0x00380c24, continue 0x00360654. */
#include "c2_destructors.h"

void c2_dtor_destroy_00380dc0(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004b2ac8);
    c2_dtor_first_00380c24((void *)((u8 *)self + 0));
    c2_dtor_next_00360654(self);
}
