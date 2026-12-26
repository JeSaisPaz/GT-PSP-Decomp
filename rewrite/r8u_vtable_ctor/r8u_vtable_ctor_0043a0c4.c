/* GT PSP EBOOT 0x0043a0c4 - stores vtable 0x004d2ed8 and initializes via 0x0031b878 */
#include "r8u_vtable_ctor.h"

void *r8u_vtable_ctor_0043a0c4(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d2ed8);
    return r8u_base_init_0031b878(self);
}
