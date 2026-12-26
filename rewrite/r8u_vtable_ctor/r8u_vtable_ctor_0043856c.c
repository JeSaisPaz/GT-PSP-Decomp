/* GT PSP EBOOT 0x0043856c - stores vtable 0x004d23d8 and initializes via 0x00360654 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_0043856c(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d23d8);
    r8u_release_00360654(self);
}
