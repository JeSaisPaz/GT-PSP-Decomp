/* GT PSP EBOOT 0x00033930 - allocate a 0x14-byte object, construct it and register it with the owner. */
#include "r1_core.h"

u32 core_alloc_register_00033930(GtObjectPrefix *owner)
{
    u8 *block = core_alloc_00257c20(0x14u, 4u);
    core_construct_00033468(block);
    return core_register_00272ab4(owner, (GT_PTR32(u8) *) &block);
}
