/* GT PSP EBOOT 0x0043b804 - stores vtable 0x004d3118 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_0043b804(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d3118);
}
