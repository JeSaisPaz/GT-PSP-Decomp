/* GT PSP EBOOT 0x00448894 - stores vtable 0x004d3d50 and initializes via 0x0031bd74 */
#include "r8u_vtable_ctor.h"

void *r8u_vtable_ctor_00448894(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d3d50);
    return r8u_base_init_0031bd74(self);
}
