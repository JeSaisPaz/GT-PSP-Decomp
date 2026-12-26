/* GT PSP EBOOT 0x003119f4 - reset vtable 0x004d5088, run member destructor 0x00311944, continue 0x00309ddc. */
#include "c2_destructors.h"

u32 c2_dtor_destroy_member_003119f4(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d5088);
    c2_dtor_first_00311944((void *)((u8 *)self + 248));
    return c2_dtor_next_00309ddc(self);
}
