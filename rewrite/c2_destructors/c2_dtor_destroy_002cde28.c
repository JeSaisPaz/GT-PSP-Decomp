/* GT PSP EBOOT 0x002cde28 - reset vtable 0x004d2c70, run member destructor 0x002cddb0, continue 0x002b4888. */
#include "c2_destructors.h"

void c2_dtor_destroy_002cde28(C2DtorObj *self, u32 value2, u32 value3, float fvalue4)
{
  (void) value2;
  (void) value3;
  (void) fvalue4;
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d2c70);
    c2_dtor_first_002cddb0((void *)((u8 *)self + 0));
    c2_dtor_next_002b4888(self);
}
