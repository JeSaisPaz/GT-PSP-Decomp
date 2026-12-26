/* GT PSP EBOOT 0x001f5b34 - return indirect base word at [self+0] plus index*32 (element address). */
#include "r4_leaf.h"

u32 r4_leaf_indexed_addr_001f5b34(void *self, u32 index)
{
    const R4LeafIndirectBase *view = self;
    return view->f_00 + (index << 5);
}
