/* GT PSP EBOOT 0x000096ac - construct a core object with vtables 0x004b5550 / 0x004b5788. */
#include "r1_core.h"

const u8 *fn_000096ac(GtObjectPrefix *self)
{
    GtCoreObjectF0 *object = (GtCoreObjectF0 *)self;

    core_base_ctor_00167df8(self);
    GT_STORE_P(object->header.vtbl , core_vtable_004b5550);
    GT_STORE_P(object->second_vtbl , core_vtable_004b5788);
    return GT_LOAD_P(const u8, object->second_vtbl);
}
