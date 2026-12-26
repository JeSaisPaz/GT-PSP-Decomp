/* GT PSP EBOOT 0x0042c888 - stores vtable 0x004d0fd0 and initializes via 0x0026e654 */
#include "r8u_vtable_ctor.h"

u32 r8u_vtable_ctor_0042c888(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d0fd0);
    return r8u_base_init_0026e654(self);
}
