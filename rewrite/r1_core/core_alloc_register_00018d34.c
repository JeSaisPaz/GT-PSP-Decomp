/* GT PSP EBOOT 0x00018d34 - allocate a 0x1c-byte object, construct it and register it with the owner. */
#include "r1_core.h"

void core_alloc_register_00018d34(GtObjectPrefix *owner)
{
    u8 *block = core_alloc_00257c20(0x1cu, 4u);
    core_construct_00018be8(block);
    core_register_00272ab4(owner, (GT_PTR32(u8) *) &block);
}
