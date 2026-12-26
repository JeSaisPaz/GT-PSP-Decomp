/* GT PSP EBOOT 0x00416414 - reset vtable 0x004cdda0, run member destructor 0x0031a11c, continue 0x00360654. */
#include "c2_destructors.h"

void c2_dtor_destroy_00416414(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004cdda0);
    c2_dtor_first_0031a11c((void *)((u8 *)self + 0));
    c2_dtor_next_00360654(self);
}
