/* GT PSP EBOOT 0x00430188 - stores vtable 0x004d1388 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_00430188(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d1388);
}
