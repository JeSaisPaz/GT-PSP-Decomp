/* GT PSP EBOOT 0x0043b814 - stores vtable 0x004d3118 and initializes via 0x00360654 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_0043b814(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d3118);
    r8u_release_00360654(self);
}
