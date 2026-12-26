/* GT PSP EBOOT 0x0043b9c4 - stores vtable 0x004d31e8 and initializes via 0x002f084c */
#include "r8u_vtable_ctor.h"

void *r8u_vtable_ctor_0043b9c4(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d31e8);
    return r8u_base_init_002f084c(self);
}
