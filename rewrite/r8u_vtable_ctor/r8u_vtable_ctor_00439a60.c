/* GT PSP EBOOT 0x00439a60 - stores vtable 0x004d2b10 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_00439a60(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d2b10);
}
