/* GT PSP EBOOT 0x00134088 - Compare a query string with the GTID name at an entry index,
 * ordering by length first (stored u16 includes the NUL). */
/* gt-byte-format: gtdb */
#include "specdb.h"

s32 gtid_compare_key_at(GtSpecIdTable *table, const char *key, u32 index, u32 key_len)
{
    const u8 *buf = GT_LOAD_P(const u8, table->buffer);
    u32 count = spec_rd32(buf + 4);
    const u8 *p = buf + 0x10 + count * 8 + spec_rd32(buf + 0x10 + index * 8);
    s32 len = (s32)spec_rd16(p) - 1;

    if (len == (s32)key_len)
        return gt_memcmp(key, p + 2, (u32)len);
    return (s32)key_len - len;
}
