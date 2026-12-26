/* GT PSP EBOOT 0x0044bbfc - stores vtable 0x004d55f0 and initializes via 0x0031b878 */
#include "r8u_vtable_ctor.h"

void *r8u_vtable_ctor_0044bbfc(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d55f0);
    return r8u_base_init_0031b878(self);
}
