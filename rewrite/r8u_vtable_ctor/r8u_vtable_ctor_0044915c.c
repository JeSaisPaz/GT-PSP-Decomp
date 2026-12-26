/* GT PSP EBOOT 0x0044915c - stores vtable 0x004bbf88 and initializes via 0x00360654 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_0044915c(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004bbf88);
    r8u_release_00360654(self);
}
