/* GT PSP EBOOT 0x00429ee4 - stores vtable 0x004ba7c8 and initializes via 0x00360654 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_00429ee4(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004ba7c8);
    r8u_release_00360654(self);
}
