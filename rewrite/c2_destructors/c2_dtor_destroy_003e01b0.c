/* GT PSP EBOOT 0x003e01b0 - reset vtable 0x004c2928, run member destructor 0x003aaf88, continue 0x00360654. */
#include "c2_destructors.h"

void c2_dtor_destroy_003e01b0(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004c2928);
    c2_dtor_first_003aaf88((void *)((u8 *)self + 0));
    c2_dtor_next_00360654(self);
}
