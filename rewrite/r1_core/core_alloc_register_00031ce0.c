/* GT PSP EBOOT 0x00031ce0 - allocate a 0xc0-byte object, construct it and register it with the owner. */
#include "r1_core.h"

u32 core_alloc_register_00031ce0(GtObjectPrefix *owner)
{
    u8 *block = core_alloc_00257c20(0xc0u, 4u);
    core_construct_00031978(block);
    return core_register_00272ab4(owner, (GT_PTR32(u8) *) &block);
}
