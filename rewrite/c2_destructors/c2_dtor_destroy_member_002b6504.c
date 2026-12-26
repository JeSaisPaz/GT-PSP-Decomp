/* GT PSP EBOOT 0x002b6504 - reset vtable 0x004d2018, run member destructor 0x00324be0, continue 0x002b7100. */
#include "c2_destructors.h"

void c2_dtor_destroy_member_002b6504(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d2018);
    c2_dtor_first_00324be0((void *)((u8 *)self + 20));
    c2_dtor_next_002b7100(self);
}
