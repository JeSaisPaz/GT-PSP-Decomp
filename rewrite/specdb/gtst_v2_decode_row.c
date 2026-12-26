/* GT PSP EBOOT 0x00135828 - Decode one mode 1 compressed GTST v2 record. */
/* gt-byte-format: gtdb */
#include "specdb.h"

void gtst_v2_decode_row(GtSpecTbiTable *table, const u8 *row, u8 *out)
{
    u32 row_size = spec_rd32(GT_LOAD_P(const u8, table->file) + 0x18);
    u32 aligned = (row_size + 0x1EU) & ~0xFU;
    u8 descriptor[aligned];

    gtst_v2_decode_descriptor(table, row, descriptor);
    gtst_v2_expand_descriptor(table, descriptor, out);
}
