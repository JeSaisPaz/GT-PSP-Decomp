/* GT PSP EBOOT 0x00426060 - stores vtable 0x004ca9a0 and initializes via 0x002942d4 */
#include "r8u_vtable_ctor.h"

u32 r8u_vtable_ctor_00426060(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004ca9a0);
    return r8u_base_init_002942d4(self);
}
