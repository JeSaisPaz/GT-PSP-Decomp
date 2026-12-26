/* GT PSP EBOOT 0x00007ee8 - core_store_vtable_return_00007ee8. */
#include "r1_core.h"

const u8 *core_store_vtable_return_00007ee8(GtObjectPrefix *self)
{
    GT_STORE_P(self->vtbl , core_vtable_004b8dc0);
    return GT_LOAD_P(const u8, self->vtbl);
}
