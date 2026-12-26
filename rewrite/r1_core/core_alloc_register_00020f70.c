/* GT PSP EBOOT 0x00020f70 - allocate a 0x18-byte object, construct it and register it with the owner. */
#include "r1_core.h"

u32 core_alloc_register_00020f70(GtObjectPrefix *owner)
{
    u8 *block = core_alloc_00257c20(0x18u, 4u);
    core_construct_000206c0(block);
    return core_register_00272ab4(owner, (GT_PTR32(u8) *) &block);
}
