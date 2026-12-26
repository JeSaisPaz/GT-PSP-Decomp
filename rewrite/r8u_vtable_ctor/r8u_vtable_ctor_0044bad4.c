/* GT PSP EBOOT 0x0044bad4 - stores vtable 0x004d55a0 and initializes via 0x0031bd74 */
#include "r8u_vtable_ctor.h"

void *r8u_vtable_ctor_0044bad4(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d55a0);
    return r8u_base_init_0031bd74(self);
}
