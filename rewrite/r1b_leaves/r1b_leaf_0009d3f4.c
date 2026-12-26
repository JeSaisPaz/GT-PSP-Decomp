/* GT PSP EBOOT 0x0009d3f4 - set indexed table entry */
#include "r1b_leaves.h"

u32 *r1b_indexed_table_set_0009d3f4(R1bIndexedWordTable *self, u32 index, u32 value)
{
    u32 *entries = GT_LOAD_P(u32, self->entries);
    entries[index] = value;
    return entries;
}
