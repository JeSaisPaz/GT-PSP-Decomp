/* GT PSP EBOOT 0x00270628 - reset vtable 0x004cfa18, run member destructor 0x002579ec, continue 0x0026e654. */
#include "c2_destructors.h"

u32 c2_dtor_destroy_member_00270628(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004cfa18);
    c2_dtor_first_002579ec((void *)((u8 *)self + 20));
    return c2_dtor_next_0026e654(self);
}
