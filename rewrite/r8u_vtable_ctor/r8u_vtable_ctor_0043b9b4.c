/* GT PSP EBOOT 0x0043b9b4 - stores vtable 0x004d3310 and initializes via 0x002f084c */
#include "r8u_vtable_ctor.h"

void *r8u_vtable_ctor_0043b9b4(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d3310);
    return r8u_base_init_002f084c(self);
}
