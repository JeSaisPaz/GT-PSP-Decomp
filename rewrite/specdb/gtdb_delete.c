/* GT PSP EBOOT 0x00134638 - GTDB deleting destructor. */
#include "specdb.h"

void gtdb_delete(GtSpecDataTable *table)
{
    GT_STORE_P(table->vtbl , specdb_vtable_gtdb_004c27e8);
    if (GT_LOAD_P(u8, table->file) != NULL)
        specdb_free2_thunk(GT_LOAD_P(u8, table->file));
    gtst_cache_dtor2(&table->cache);
    spec_operator_delete(table);
}
