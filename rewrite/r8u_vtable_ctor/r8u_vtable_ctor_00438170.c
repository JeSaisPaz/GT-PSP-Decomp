/* GT PSP EBOOT 0x00438170 - stores vtable 0x004d2008 and initializes via 0x0031bd74 */
#include "r8u_vtable_ctor.h"

void *r8u_vtable_ctor_00438170(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d2008);
    return r8u_base_init_0031bd74(self);
}
