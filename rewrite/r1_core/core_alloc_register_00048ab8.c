/* GT PSP EBOOT 0x00048ab8 - allocate a 0x28-byte object, construct it and register it with the owner. */
#include "r1_core.h"

u32 core_alloc_register_00048ab8(GtObjectPrefix *owner)
{
    u8 *block = core_alloc_00257c20(0x28u, 4u);
    core_construct_000484e4(block);
    return core_register_00272ab4(owner, (GT_PTR32(u8) *) &block);
}
