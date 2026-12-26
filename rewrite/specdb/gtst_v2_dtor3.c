/* GT PSP EBOOT 0x00135008 - GTST v2 destructor variant (no object delete). */
#include "specdb.h"

u32 gtst_v2_dtor3(GtSpecTbiTable *table)
{
    GT_STORE_P(table->vtbl , specdb_vtable_gtst_v2_004c27f8);
    gtst_v2_release_file(table);
    gtst_v2_release_data(table);
    return gtst_cache_dtor2(&table->cache);
}
