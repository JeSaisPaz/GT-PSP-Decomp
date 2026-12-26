/* GT PSP EBOOT 0x00135ae8 - Set up GTST v2 pointers (entries, Huffman tables, data header). */
/* gt-byte-format: gtdb */
#include "specdb.h"

void gtst_v2_init_layout(GtSpecTbiTable *table)
{
    const u8 *file = GT_LOAD_P(const u8, table->file);
    u32 mode = spec_rd32(file + 8);
    u32 count = spec_rd32(file + 0x14);
    u32 stride = (mode == 1) ? count * 8 : count * 0x10;
    const u8 *entries = file + 0x20;
    const u8 *entries_end = entries + stride;

    GT_STORE_P(table->entries , entries);
    GT_STORE_P(table->entries_end , entries_end);
    GT_STORE_P(table->lookup_table , entries_end + 8);
    GT_STORE_P(table->code_list , entries_end + 0x208);
    GT_STORE_P(table->data_header , entries_end + spec_rd32(entries_end));
}
