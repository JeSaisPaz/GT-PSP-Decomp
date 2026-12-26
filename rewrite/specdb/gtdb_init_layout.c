/* GT PSP EBOOT 0x00134aa4 - Set up GTDB pointers (entries, Huffman tables, templates, rows). */
/* gt-byte-format: gtdb */
#include "specdb.h"

void gtdb_init_layout(GtSpecDataTable *table, u8 *buffer)
{
    u32 row_count = spec_rd32(buffer + 8);
    u8 *tail = buffer + 0x10 + row_count * 8;

    GT_STORE_P(table->file , buffer);
    GT_STORE_P(table->entries , buffer + 0x10);
    if ((spec_rd16(buffer + 4) & 1u) == 0) {
        GT_STORE_P(table->row_base , tail);
        return;
    }
    GT_STORE_P(table->symbol_header , tail);
    GT_STORE_P(table->direct_table , tail + 8);
    GT_STORE_P(table->codebook , tail + 0x208);
    {
        u32 a1 = spec_rd32(tail);
        u8 *t2 = tail + a1;
        u32 a2 = spec_rd32(t2);
        GT_STORE_P(table->templates_header , t2);
        GT_STORE_P(table->templates , t2 + 8);
        GT_STORE_P(table->row_base , t2 + a2);
    }
}
