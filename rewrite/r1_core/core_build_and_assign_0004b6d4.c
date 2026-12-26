/* GT PSP EBOOT 0x0004b6d4 - core_build_and_assign_0004b6d4. */
#include "r1_core.h"

u32 core_build_and_assign_0004b6d4(GtObjectPrefix *owner, u32 argument)
{
    u8 *object = core_alloc_00257c20(0x1cu, 4u);
    core_ctor_0004b5bc(object, argument);
    return core_insert_00272ab4(owner, &object);
}
