/* GT PSP EBOOT 0x0044bb60 - reset vtable 0x004d55b0, run member destructor 0x00320a0c, continue 0x00360654. */
#include "c2_destructors.h"

void c2_dtor_destroy_0044bb60(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d55b0);
    c2_dtor_first_00320a0c((void *)((u8 *)self + 0));
    c2_dtor_next_00360654(self);
}
