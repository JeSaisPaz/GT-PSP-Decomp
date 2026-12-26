/* GT PSP EBOOT 0x002d18d8 - reset vtable 0x004d2ea0, run member destructor 0x002d1834, continue 0x002d3df8. */
#include "c2_destructors.h"

void *c2_dtor_destroy_002d18d8(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d2ea0);
    c2_dtor_first_002d1834((void *)((u8 *)self + 0));
    return c2_dtor_next_002d3df8(self);
}
