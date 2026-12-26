/* GT PSP EBOOT 0x00036384 - allocate a 0x1c-byte object, construct it and register it with the owner. */
#include "r1_core.h"

u32 core_alloc_register_00036384(GtObjectPrefix *owner)
{
    u8 *block = core_alloc_00257c20(0x1cu, 4u);
    core_construct_00036244(block);
    return core_register_00272ab4(owner, (GT_PTR32(u8) *) &block);
}
