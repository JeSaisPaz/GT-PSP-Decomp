/* GT PSP EBOOT 0x004397c0 - stores vtable 0x004d2a00 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_004397c0(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d2a00);
}
