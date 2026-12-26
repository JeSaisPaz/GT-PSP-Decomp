/* GT PSP EBOOT 0x0044b038 - stores vtable 0x004d5428 and initializes via 0x00360654 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_0044b038(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d5428);
    r8u_release_00360654(self);
}
