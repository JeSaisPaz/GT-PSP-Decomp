/* GT PSP EBOOT 0x004380b0 - stores vtable 0x004d1fa8 and initializes via 0x0031b878 */
#include "r8u_vtable_ctor.h"

void *r8u_vtable_ctor_004380b0(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d1fa8);
    return r8u_base_init_0031b878(self);
}
