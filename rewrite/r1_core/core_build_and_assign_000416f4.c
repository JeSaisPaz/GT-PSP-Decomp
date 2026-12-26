/* GT PSP EBOOT 0x000416f4 - core_build_and_assign_000416f4. */
#include "r1_core.h"

u32 core_build_and_assign_000416f4(GtObjectPrefix *owner, u32 argument)
{
    u8 *object = core_alloc_00257c20(0x1cu, 4u);
    core_ctor_000415d4(object, argument);
    return core_insert_00272ab4(owner, &object);
}
