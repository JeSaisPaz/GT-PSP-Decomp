/* GT PSP EBOOT 0x0043a06c - stores vtable 0x004d2d70 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_0043a06c(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d2d70);
}
