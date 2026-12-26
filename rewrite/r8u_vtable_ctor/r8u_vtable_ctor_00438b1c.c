/* GT PSP EBOOT 0x00438b1c - stores vtable 0x004d2678 and initializes via 0x00360654 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_00438b1c(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d2678);
    r8u_release_00360654(self);
}
