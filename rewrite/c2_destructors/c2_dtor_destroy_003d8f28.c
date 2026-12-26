/* GT PSP EBOOT 0x003d8f28 - reset vtable 0x004c1f60, run member destructor 0x00121f98, continue 0x00360654. */
#include "c2_destructors.h"

void c2_dtor_destroy_003d8f28(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004c1f60);
    c2_dtor_first_00121f98((void *)((u8 *)self + 0));
    c2_dtor_next_00360654(self);
}
