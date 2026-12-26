/* GT PSP EBOOT 0x004387e0 - stores vtable 0x004d2578 and initializes via 0x00360654 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_004387e0(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d2578);
    r8u_release_00360654(self);
}
