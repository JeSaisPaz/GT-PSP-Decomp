/* GT PSP EBOOT 0x00133dcc - Check GTID magic on an index object's loaded buffer. */
/* gt-byte-format: gtdb */
#include "specdb.h"

u32 gtid_valid_magic(GtSpecIdTable *table)
{
    return spec_rd32(GT_LOAD_P(const u8, table->buffer)) == GT_MAGIC_GTID;
}
