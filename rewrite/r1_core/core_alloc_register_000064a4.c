/* GT PSP EBOOT 0x000064a4 - allocate a 0x120-byte object, construct it and register it with the owner. */
#include "r1_core.h"

u32 core_alloc_register_000064a4(GtObjectPrefix *owner)
{
    u8 *block = core_alloc_00257c20(0x120u, 4u);
    core_construct_00006330(block);
    return core_register_001fd3d0(owner, (GT_PTR32(u8) *) &block);
}
