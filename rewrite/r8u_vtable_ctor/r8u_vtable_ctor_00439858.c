/* GT PSP EBOOT 0x00439858 - stores vtable 0x004d2a88 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_00439858(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d2a88);
}
