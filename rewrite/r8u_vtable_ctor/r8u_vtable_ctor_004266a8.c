/* GT PSP EBOOT 0x004266a8 - stores vtable 0x004d0580 and initializes via 0x0027c36c */
#include "r8u_vtable_ctor.h"

u32 r8u_vtable_ctor_004266a8(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d0580);
    return r8u_base_init_0027c36c(self);
}
