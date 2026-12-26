/* GT PSP EBOOT 0x00044e18 - core_build_and_assign_00044e18. */
#include "r1_core.h"

u32 core_build_and_assign_00044e18(GtObjectPrefix *owner, u32 argument)
{
    u8 *object = core_alloc_00257c20(0x1cu, 4u);
    core_ctor_00044d00(object, argument);
    return core_insert_00272ab4(owner, &object);
}
