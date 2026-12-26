/* GT PSP EBOOT 0x00007d18 - construct a core object with vtables 0x004b6148 / 0x004b6380. */
#include "r1_core.h"

const u8 *fn_00007d18(GtObjectPrefix *self)
{
    GtCoreObjectF0 *object = (GtCoreObjectF0 *)self;

    core_base_ctor_00167df8(self);
    GT_STORE_P(object->header.vtbl , core_vtable_004b6148);
    GT_STORE_P(object->second_vtbl , core_vtable_004b6380);
    object->field_e8 = 0u;
    object->field_ec = 0u;
    return GT_LOAD_P(const u8, object->header.vtbl);
}
