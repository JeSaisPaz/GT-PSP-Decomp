/* GT PSP EBOOT 0x002bb9d8 - reset vtable 0x004d24a8, run member destructor 0x0031b878, continue 0x00360654. */
#include "c2_destructors.h"

void c2_dtor_destroy_002bb9d8(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d24a8);
    c2_dtor_first_0031b878((void *)((u8 *)self + 0));
    c2_dtor_next_00360654(self);
}
