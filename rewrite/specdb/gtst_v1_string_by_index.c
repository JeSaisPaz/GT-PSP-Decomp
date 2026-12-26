/* GT PSP EBOOT 0x00133d90 - Return the string bytes of GTST v1 record index. */
/* gt-byte-format: gtdb */
#include "specdb.h"

const char *gtst_v1_string_by_index(GtSpecStrTable *table, u32 index)
{
    const u8 *buf = GT_LOAD_P(const u8, table->buffer);
    u32 count = spec_rd32(buf + 4);
    if (index >= count)
        return NULL;
    return (const char *)(buf + count * 4 + spec_rd32(buf + 0x10 + index * 4) + 0x12);
}
