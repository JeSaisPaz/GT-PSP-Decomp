/* GT PSP EBOOT 0x00438a9c - stores vtable 0x004bb488 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_00438a9c(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004bb488);
}
