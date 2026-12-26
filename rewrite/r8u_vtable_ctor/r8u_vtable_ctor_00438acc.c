/* GT PSP EBOOT 0x00438acc - stores vtable 0x004bb488 and initializes via 0x00360654 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_00438acc(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004bb488);
    r8u_release_00360654(self);
}
