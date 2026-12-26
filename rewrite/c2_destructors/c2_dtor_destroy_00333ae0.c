/* GT PSP EBOOT 0x00333ae0 - reset vtable 0x004d68d8, run member destructor 0x003339e0, continue 0x00360654. */
#include "c2_destructors.h"

void c2_dtor_destroy_00333ae0(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d68d8);
    c2_dtor_first_003339e0((void *)((u8 *)self + 0));
    c2_dtor_next_00360654(self);
}
