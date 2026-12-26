/* GT PSP EBOOT 0x004485e8 - stores vtable 0x004d3b10 and initializes via 0x0031b878 */
#include "r8u_vtable_ctor.h"

void *r8u_vtable_ctor_004485e8(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d3b10);
    return r8u_base_init_0031b878(self);
}
