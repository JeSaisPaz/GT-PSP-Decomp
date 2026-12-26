/* GT PSP EBOOT 0x00029968 - allocate a 0x20-byte object, construct it and register it with the owner. */
#include "r1_core.h"

u32 core_alloc_register_00029968(GtObjectPrefix *owner)
{
    u8 *block = core_alloc_00257c20(0x20u, 4u);
    core_construct_00029838(block);
    return core_register_00226218(owner, (GT_PTR32(u8) *) &block);
}
