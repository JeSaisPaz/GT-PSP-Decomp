/* GT PSP EBOOT 0x004385e0 - stores vtable 0x004d24a8 and initializes via 0x0031b878 */
#include "r8u_vtable_ctor.h"

void *r8u_vtable_ctor_004385e0(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d24a8);
    return r8u_base_init_0031b878(self);
}
