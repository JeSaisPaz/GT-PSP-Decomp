/* GT PSP EBOOT 0x0043b504 - stores vtable 0x004d30b0 and initializes via 0x00360654 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_0043b504(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d30b0);
    r8u_release_00360654(self);
}
