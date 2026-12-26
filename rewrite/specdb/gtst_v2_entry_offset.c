/* GT PSP EBOOT 0x00135898 - Offset of GTST v2 entry's data (mode 1 8-byte entry / mode 2 16-byte entry). */
/* gt-byte-format: gtdb */
#include "specdb.h"

u32 gtst_v2_entry_offset(GtSpecTbiTable *table, s32 index)
{
    if (spec_rd32(GT_LOAD_P(const u8, table->file) + 8) == 1) {
        return spec_rd32(GT_LOAD_P(const u8, table->entries) + index * 8 + 4);
    }
    const u8 *p = gtst_v2_entry_ptr(table, (u32)index);
    return spec_rd32(p + 4);
}
