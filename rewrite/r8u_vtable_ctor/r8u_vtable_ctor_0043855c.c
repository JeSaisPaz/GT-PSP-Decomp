/* GT PSP EBOOT 0x0043855c - stores vtable 0x004d23d8 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_0043855c(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d23d8);
}
