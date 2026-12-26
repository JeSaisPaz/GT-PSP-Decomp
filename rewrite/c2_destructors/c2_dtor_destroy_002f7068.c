/* GT PSP EBOOT 0x002f7068 - reset vtable 0x004d3798, run member destructor 0x002f702c, continue 0x00360654. */
#include "c2_destructors.h"

void c2_dtor_destroy_002f7068(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d3798);
    c2_dtor_first_002f702c((void *)((u8 *)self + 0));
    c2_dtor_next_00360654(self);
}
