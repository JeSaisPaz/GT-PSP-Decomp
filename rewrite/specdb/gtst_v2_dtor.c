/* GT PSP EBOOT 0x00134f88 - GTST v2 deleting destructor. */
#include "specdb.h"

void gtst_v2_dtor(GtSpecTbiTable *table)
{
    GT_STORE_P(table->vtbl , specdb_vtable_gtst_v2_004c27f8);
    gtst_v2_release_file(table);
    gtst_v2_release_data(table);
    gtst_cache_dtor2(&table->cache);
    spec_operator_delete(table);
}
