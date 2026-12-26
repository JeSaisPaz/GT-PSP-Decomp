/* GT PSP EBOOT 0x00438104 - reset vtable 0x004d1f98, run member destructor 0x0031bd74, continue 0x00360654. */
#include "c2_destructors.h"

void c2_dtor_destroy_00438104(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d1f98);
    c2_dtor_first_0031bd74((void *)((u8 *)self + 0));
    c2_dtor_next_00360654(self);
}
