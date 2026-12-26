/* GT PSP EBOOT 0x0044ba5c - stores vtable 0x004d5460 and initializes via 0x00360654 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_0044ba5c(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d5460);
    r8u_release_00360654(self);
}
