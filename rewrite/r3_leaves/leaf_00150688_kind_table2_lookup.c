/* GT PSP EBOOT 0x00150688 - second kind table indexed by the index argument. */
#include "r3_leaves.h"

u32 leaf_00150688_kind_table2_lookup(u32 unused, u32 index)
{
    (void)unused;
    return r3_hot_data_004da130[index];
}
