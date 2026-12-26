/* GT PSP EBOOT 0x00438690 - stores vtable 0x004d24e8 and initializes via 0x0030823c */
#include "r8u_vtable_ctor.h"

u32 r8u_vtable_ctor_00438690(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d24e8);
    return r8u_base_init_0030823c(self);
}
