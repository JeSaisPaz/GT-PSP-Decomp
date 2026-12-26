/* GT PSP EBOOT 0x00439f1c - stores vtable 0x004bb488 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_00439f1c(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004bb488);
}
