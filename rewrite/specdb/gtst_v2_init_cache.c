/* GT PSP EBOOT 0x00135bc0 - Initialize the 10-slot row cache for mode 1 compressed GTST v2 files. */
/* gt-byte-format: gtdb */
#include "specdb.h"

void gtst_v2_init_cache(GtSpecTbiTable *table)
{
    const u8 *file = GT_LOAD_P(const u8, table->file);
    if (spec_rd32(file + 8) == 1 && (spec_rd32(file + 0xc) & 0xFu) == 1)
        gtst_cache_init(&table->cache, spec_rd32(file + 0x18), 10);
}
