/* GT PSP EBOOT 0x0044b46c - stores vtable 0x004d5428 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_0044b46c(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d5428);
}
