/* GT PSP EBOOT 0x0043302c - stores vtable 0x004ca540 and initializes via 0x002942d4 */
#include "r8u_vtable_ctor.h"

u32 r8u_vtable_ctor_0043302c(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004ca540);
    return r8u_base_init_002942d4(self);
}
