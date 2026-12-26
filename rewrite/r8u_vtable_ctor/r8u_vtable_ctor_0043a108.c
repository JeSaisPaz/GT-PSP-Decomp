/* GT PSP EBOOT 0x0043a108 - stores vtable 0x004d2f68 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_0043a108(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d2f68);
}
