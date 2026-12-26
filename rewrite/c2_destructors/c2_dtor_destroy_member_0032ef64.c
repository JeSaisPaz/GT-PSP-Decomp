/* GT PSP EBOOT 0x0032ef64 - reset vtable 0x004d6840, run member destructor 0x00330da0, continue 0x0031d9c0. */
#include "c2_destructors.h"

void *c2_dtor_destroy_member_0032ef64(C2DtorObj *self)
{
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d6840);
    c2_dtor_first_00330da0((void *)((u8 *)self + 4));
    return c2_dtor_next_0031d9c0(self);
}
