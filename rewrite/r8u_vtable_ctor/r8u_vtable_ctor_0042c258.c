/* GT PSP EBOOT 0x0042c258 - stores vtable 0x004d08e0 and initializes via 0x0029a848 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_0042c258(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d08e0);
    r8u_base_init_0029a848(self);
}
