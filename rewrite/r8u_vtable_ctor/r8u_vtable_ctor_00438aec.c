/* GT PSP EBOOT 0x00438aec - stores vtable 0x004d2628 and initializes via 0x00360654 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_00438aec(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d2628);
    r8u_release_00360654(self);
}
