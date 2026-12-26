/* GT PSP EBOOT 0x00350760 - write decreasing bit lengths into eight table entries */
#include "r7_stream.h"

void stream_tag_table_set_run_00350760(R7StreamTagTable *table, s32 value_a, s32 value_b)
{
    s32 a_len;
    s32 b_len;
    s32 a_next;
    s32 b_next;
    s32 i;

    a_len = 0x20 - (s32)r7st_clz32((u32)value_a - 1u);
    b_len = 0x20 - (s32)r7st_clz32((u32)value_b - 1u);
    for (i = 0; i != 8; i++) {
        a_next = a_len - 1;
        b_next = b_len - 1;
        table->entries[i].first = (s8)a_len;
        if (a_next < 0)
            a_next = 0;
        table->entries[i].second = (s8)b_len;
        if (b_next < 0)
            b_next = 0;
        a_len = a_next;
        b_len = b_next;
    }
}
