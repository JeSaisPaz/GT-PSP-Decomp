/* GT PSP EBOOT 0x001345b0 - GTDB destructor: free the loaded .dbt buffer and row cache. */
#include "specdb.h"

u32 gtdb_dtor(GtSpecDataTable *table)
{
    GT_STORE_P(table->vtbl , specdb_vtable_gtdb_004c27e8);
    if (GT_LOAD_P(u8, table->file) != NULL)
        specdb_free2_thunk(GT_LOAD_P(u8, table->file));
    return gtst_cache_dtor2(&table->cache);
}
