/* GT PSP EBOOT 0x00432fe0 - stores vtable 0x004c9bb8 and initializes via 0x002942d4 */
#include "r8u_vtable_ctor.h"

u32 r8u_vtable_ctor_00432fe0(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004c9bb8);
    return r8u_base_init_002942d4(self);
}
