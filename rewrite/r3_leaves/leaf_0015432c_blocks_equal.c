/* GT PSP EBOOT 0x0015432C - compare two 0x20-byte blocks for equality. */
#include "r3_leaves.h"

u32 leaf_0015432c_blocks_equal(const R3Block32 *a, const R3Block32 *b)
{
    return r3_fn_00332170(a, b, sizeof(R3Block32)) == 0;
}
