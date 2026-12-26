/* GT PSP EBOOT 0x00309ca8 - reset vtable 0x004d3c08, run member destructor 0x0030824c, continue 0x00309ddc. */
#include "c2_destructors.h"

u32 c2_dtor_destroy_member_00309ca8(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d3c08);
    c2_dtor_first_0030824c((void *)((u8 *)self + 248));
    return c2_dtor_next_00309ddc(self);
}
