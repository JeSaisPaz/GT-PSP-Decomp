/* GT PSP EBOOT 0x004458e4 - stores vtable 0x004d39c8 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_004458e4(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d39c8);
}
