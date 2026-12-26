/* GT PSP EBOOT 0x0043a168 - reset vtable 0x004d2fa8, run member destructor 0x0032770c, continue 0x00360654. */
#include "c2_destructors.h"

void c2_dtor_destroy_0043a168(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d2fa8);
    c2_dtor_first_0032770c((void *)((u8 *)self + 0));
    c2_dtor_next_00360654(self);
}
