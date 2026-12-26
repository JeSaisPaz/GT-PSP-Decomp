/* GT PSP EBOOT 0x00438abc - stores vtable 0x004bb488 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_00438abc(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004bb488);
}
