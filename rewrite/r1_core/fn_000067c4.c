/* GT PSP EBOOT 0x000067c4 - allocate a 0xf0-byte core object, construct it and register it. */
#include "r1_core.h"

u32 fn_000067c4(GtObjectPrefix *owner)
{
    GtCoreObjectF0 *object = (GtCoreObjectF0 *)core_alloc_00257c20(0xf0u, 4u);

    fn_00006574((GtObjectPrefix *)object);
    return core_insert_00165190(owner, &object);
}
