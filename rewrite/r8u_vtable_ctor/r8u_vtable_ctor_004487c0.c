/* GT PSP EBOOT 0x004487c0 - stores vtable 0x004d3b38 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_004487c0(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d3b38);
}
