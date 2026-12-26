/* GT PSP EBOOT 0x00134018 - Return the name string whose GTID entry has the given row key. */
/* gt-byte-format: gtdb */
#include "specdb.h"

const char *gtid_string_by_row_key(GtSpecIdTable *table, u32 row_key)
{
    const u8 *buf = GT_LOAD_P(const u8, table->buffer);
    u32 count = spec_rd32(buf + 4);
    u32 i;

    for (i = 0; i < count; i++) {
        if (spec_rd32(buf + 0x14 + i * 8) == row_key)
            return (const char *)(buf + count * 8 + spec_rd32(buf + 0x10 + i * 8) + 0x12);
    }
    return NULL;
}
