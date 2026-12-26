/* GT PSP EBOOT 0x003a91f4 - reset vtable 0x004bd730, run member destructor 0x002ee0e8, continue 0x00360654. */
#include "c2_destructors.h"

void c2_dtor_destroy_003a91f4(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004bd730);
    c2_dtor_first_002ee0e8((void *)((u8 *)self + 0));
    c2_dtor_next_00360654(self);
}
