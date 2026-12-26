/* GT PSP EBOOT 0x000316c0 - allocate a 0x88-byte object, construct it and register it with the owner. */
#include "r1_core.h"

u32 core_alloc_register_000316c0(GtObjectPrefix *owner)
{
    u8 *block = core_alloc_00257c20(0x88u, 4u);
    core_construct_00031550(block);
    return core_register_0020bd20(owner, (GT_PTR32(u8) *) &block);
}
