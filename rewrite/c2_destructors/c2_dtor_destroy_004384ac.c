/* GT PSP EBOOT 0x004384ac - reset vtable 0x004d2360, run member destructor 0x0032084c, continue 0x00360654. */
#include "c2_destructors.h"

void c2_dtor_destroy_004384ac(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d2360);
    c2_dtor_first_0032084c((void *)((u8 *)self + 0));
    c2_dtor_next_00360654(self);
}
