/* GT PSP EBOOT 0x00440700 - stores vtable 0x004bb428 and initializes via 0x00360654 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_00440700(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004bb428);
    r8u_release_00360654(self);
}
