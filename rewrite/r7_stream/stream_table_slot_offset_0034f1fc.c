/* GT PSP EBOOT 0x0034f1fc - address stored as an offset from a slot table entry */
#include "r7_stream.h"

u8 *stream_table_slot_offset_0034f1fc(R7StreamTable *table, s32 index)
{
    return (u8 *)table + table->slots[index].offset;
}
