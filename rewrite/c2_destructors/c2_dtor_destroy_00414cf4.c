/* GT PSP EBOOT 0x00414cf4 - reset vtable 0x004cc5c0, run member destructor 0x00309c70, continue 0x00360654. */
#include "c2_destructors.h"

void c2_dtor_destroy_00414cf4(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004cc5c0);
    c2_dtor_first_00309c70((void *)((u8 *)self + 0));
    c2_dtor_next_00360654(self);
}
