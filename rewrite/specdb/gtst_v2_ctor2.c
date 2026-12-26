/* GT PSP EBOOT 0x00134eac - GTST v2 index constructor (duplicate instantiation). */
#include "specdb.h"

void gtst_v2_ctor2(GtSpecTbiTable *table)
{
    GT_STORE_P(table->vtbl , specdb_vtable_gtst_v2_004c27f8);
    gtst_cache_ctor(&table->cache);
    GT_STORE_P(table->file , NULL);
    GT_STORE_P(table->data_blob , NULL);
    table->data_path[0] = '\0';
    gtst_v2_clear_ptrs(table);
}
