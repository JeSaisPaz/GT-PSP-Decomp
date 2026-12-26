/* GT PSP EBOOT 0x00133b0c - Check GTST v1 magic on a string table's loaded buffer. */
/* gt-byte-format: gtdb */
#include "specdb.h"

u32 gtst_v1_valid_magic(GtSpecStrTable *table)
{
    return spec_rd32(GT_LOAD_P(const u8, table->buffer)) == GT_MAGIC_GTST;
}
