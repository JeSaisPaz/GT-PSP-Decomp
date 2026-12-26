/* GT PSP EBOOT 0x004485c8 - stores vtable 0x004d3b38 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_004485c8(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d3b38);
}
