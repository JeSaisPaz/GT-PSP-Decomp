/* GT PSP EBOOT 0x002b9208 - reset vtable 0x004d2308, run member destructor 0x0043846c, continue 0x00360654. */
#include "c2_destructors.h"

void c2_dtor_destroy_member_002b9208(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d2308);
    c2_dtor_first_0043846c((void *)((u8 *)self + 32));
    c2_dtor_next_00360654(self);
}
