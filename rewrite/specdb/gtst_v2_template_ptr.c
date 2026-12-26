/* GT PSP EBOOT 0x001356d8 - Pointer to a mode 1 GTST v2 template row. */
/* gt-byte-format: gtdb */
#include "specdb.h"

u8 *gtst_v2_template_ptr(GtSpecTbiTable *table, u32 index)
{
    u32 row_size = spec_rd32(GT_LOAD_P(const u8, table->file) + 0x18);
    return (u8 *)(GT_LOAD_P(const u8, table->data_header) + 8 + row_size * index);
}
