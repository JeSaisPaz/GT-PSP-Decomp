/* GT PSP EBOOT 0x00179548 - store the 0x08CCE0F8 vtable pointer at self+0. */
#include "r3_leaves.h"

void leaf_00179548_set_vtable_e0f8(R3VtblObj *self)
{
    GT_STORE_P(self->vtbl , r3_vtable_004ca0f8);
}
