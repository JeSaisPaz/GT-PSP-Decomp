/* GT PSP EBOOT 0x0043b93c - reset vtable 0x004d3310, run member destructor 0x002f084c, continue 0x00360654. */
#include "c2_destructors.h"

void c2_dtor_destroy_0043b93c(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d3310);
    c2_dtor_first_002f084c((void *)((u8 *)self + 0));
    c2_dtor_next_00360654(self);
}
