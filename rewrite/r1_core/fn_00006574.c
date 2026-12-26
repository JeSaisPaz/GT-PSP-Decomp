/* GT PSP EBOOT 0x00006574 - construct a two-vtable core object with vtables 0x004b5ef0 / 0x004b6128. */
#include "r1_core.h"

const u8 *fn_00006574(GtObjectPrefix *self)
{
    GtCoreObjectF0 *object = (GtCoreObjectF0 *)self;

    core_base_ctor_00167df8(self);
    GT_STORE_P(object->header.vtbl , core_vtable_004b5ef0);
    GT_STORE_P(object->second_vtbl , core_vtable_004b6128);
    return GT_LOAD_P(const u8, object->second_vtbl);
}
