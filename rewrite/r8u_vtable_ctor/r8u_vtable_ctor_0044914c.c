/* GT PSP EBOOT 0x0044914c - stores vtable 0x004bbf88 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_0044914c(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004bbf88);
}
