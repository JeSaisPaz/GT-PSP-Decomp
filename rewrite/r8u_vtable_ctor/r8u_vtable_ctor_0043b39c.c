/* GT PSP EBOOT 0x0043b39c - stores vtable 0x004d30b0 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_0043b39c(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d30b0);
}
