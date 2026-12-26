/* GT PSP EBOOT 0x0042c70c - stores vtable 0x004b3440 and initializes via 0x002794e4 */
#include "r8u_vtable_ctor.h"

u32 r8u_vtable_ctor_0042c70c(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004b3440);
    return r8u_destroy_002794e4(self);
}
