/* GT PSP EBOOT 0x00430228 - stores vtable 0x004d1388 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_00430228(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d1388);
}
