/* GT PSP EBOOT 0x002d13d8 - reset vtable 0x004d2e90, run member destructor 0x002d1394, continue 0x00360654. */
#include "c2_destructors.h"

void c2_dtor_destroy_002d13d8(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d2e90);
    c2_dtor_first_002d1394((void *)((u8 *)self + 0));
    c2_dtor_next_00360654(self);
}
