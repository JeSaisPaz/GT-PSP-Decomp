/* GT PSP EBOOT 0x0044bab4 - stores vtable 0x004d54d0 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_0044bab4(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d54d0);
}
