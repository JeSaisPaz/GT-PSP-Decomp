/* GT PSP EBOOT 0x0046b628 - reset vtable 0x004d7df0, run member destructor 0x0035934c, continue 0x00360654. */
#include "c2_destructors.h"

void c2_dtor_destroy_member_0046b628(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d7df0);
    c2_dtor_first_0035934c((void *)((u8 *)self + 28));
    c2_dtor_next_00360654(self);
}
