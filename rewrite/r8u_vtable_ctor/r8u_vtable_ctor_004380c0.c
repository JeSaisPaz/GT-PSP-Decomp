/* GT PSP EBOOT 0x004380c0 - stores vtable 0x004d1f98 and initializes via 0x0031bd74 */
#include "r8u_vtable_ctor.h"

void *r8u_vtable_ctor_004380c0(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d1f98);
    return r8u_base_init_0031bd74(self);
}
