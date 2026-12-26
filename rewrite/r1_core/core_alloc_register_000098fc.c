/* GT PSP EBOOT 0x000098fc - allocate a 0xf0-byte object, construct it and register it with the owner. */
#include "r1_core.h"

u32 core_alloc_register_000098fc(GtObjectPrefix *owner)
{
    u8 *block = core_alloc_00257c20(0xf0u, 4u);
    core_construct_000096ac(block);
    return core_register_00165190(owner, (GT_PTR32(u8) *) &block);
}
