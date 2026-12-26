/* GT PSP EBOOT 0x0027129c - reset vtable 0x004cfaa0, run member destructor 0x002579ec, continue 0x00282d24. */
#include "c2_destructors.h"

u32 c2_dtor_destroy_member_0027129c(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004cfaa0);
    c2_dtor_first_002579ec((void *)((u8 *)self + 20));
    return c2_dtor_next_00282d24(self);
}
