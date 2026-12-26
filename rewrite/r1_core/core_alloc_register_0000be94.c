/* GT PSP EBOOT 0x0000be94 - allocate a 0xf0-byte object, construct it and register it with the owner. */
#include "r1_core.h"

u32 core_alloc_register_0000be94(GtObjectPrefix *owner)
{
    u8 *block = core_alloc_00257c20(0xf0u, 4u);
    core_construct_0000bcd8(block);
    return core_register_00165190(owner, (GT_PTR32(u8) *) &block);
}
