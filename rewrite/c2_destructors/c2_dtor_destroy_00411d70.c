/* GT PSP EBOOT 0x00411d70 - reset vtable 0x004cc4a0, run member destructor 0x00320a0c, continue 0x00360654. */
#include "c2_destructors.h"

void c2_dtor_destroy_00411d70(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004cc4a0);
    c2_dtor_first_00320a0c((void *)((u8 *)self + 0));
    c2_dtor_next_00360654(self);
}
