/* GT PSP EBOOT 0x0042991c - stores vtable 0x004d0610 and initializes via 0x00282d24 */
#include "r8u_vtable_ctor.h"

u32 r8u_vtable_ctor_0042991c(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d0610);
    return r8u_base_init_00282d24(self);
}
