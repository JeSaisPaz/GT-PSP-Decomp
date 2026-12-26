/* GT PSP EBOOT 0x00350730 - write the bit lengths of two values into one table entry */
#include "r7_stream.h"

void stream_tag_table_set_one_00350730(R7StreamTagTable *table, s32 index, s32 value_a, s32 value_b)
{
    R7StreamTagEntry *entry;

    entry = table->entries + index;
    entry->second = (s8)(32 - (s8)r7st_clz32((u32)value_b - 1u));
    entry->first = (s8)(32 - (s8)r7st_clz32((u32)value_a - 1u));
}
