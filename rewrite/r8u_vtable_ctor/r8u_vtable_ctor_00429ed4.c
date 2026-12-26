/* GT PSP EBOOT 0x00429ed4 - stores vtable 0x004ba7c8 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_00429ed4(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004ba7c8);
}
