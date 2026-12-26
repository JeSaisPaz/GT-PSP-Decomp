/* GT PSP EBOOT 0x0044c524 - stores vtable 0x004d67a8 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_0044c524(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d67a8);
}
