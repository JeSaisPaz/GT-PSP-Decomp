/* GT PSP EBOOT 0x00320884 - reset vtable 0x004d5610, run member destructor 0x00324dc4, continue 0x00320a0c. */
#include "c2_destructors.h"

void *c2_dtor_destroy_member_00320884(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d5610);
    c2_dtor_first_00324dc4((void *)((u8 *)self + 28));
    return c2_dtor_next_00320a0c(self);
}
