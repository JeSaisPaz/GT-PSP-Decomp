/* GT PSP EBOOT 0x002f719c - reset vtable 0x004d38a0, run member destructor 0x002f6c7c, continue 0x002f712c. */
#include "c2_destructors.h"

u32 c2_dtor_destroy_002f719c(C2DtorObj *self, float fvalue2)
{
  (void) fvalue2;
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d38a0);
    c2_dtor_first_002f6c7c((void *)((u8 *)self + 0));
    return c2_dtor_next_002f712c(self);
}
