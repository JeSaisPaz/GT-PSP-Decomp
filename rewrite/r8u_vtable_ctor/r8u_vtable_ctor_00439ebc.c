/* GT PSP EBOOT 0x00439ebc - stores vtable 0x004d2d08 and initializes via 0x00360654 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_00439ebc(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d2d08);
    r8u_release_00360654(self);
}
