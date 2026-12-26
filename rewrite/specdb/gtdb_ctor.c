/* GT PSP EBOOT 0x001344f8 - GTDB table constructor. */
#include "specdb.h"

void gtdb_ctor(GtSpecDataTable *table)
{
    GT_STORE_P(table->vtbl , specdb_vtable_gtdb_004c27e8);
    gtst_cache_ctor(&table->cache);
    table->size = 0xFFFFFFFFu;
    GT_STORE_P(table->row_base , NULL);
    GT_STORE_P(table->file , NULL);
    GT_STORE_P(table->entries , NULL);
    GT_STORE_P(table->symbol_header , NULL);
    GT_STORE_P(table->direct_table , NULL);
    GT_STORE_P(table->codebook , NULL);
    GT_STORE_P(table->templates_header , NULL);
    GT_STORE_P(table->templates , NULL);
}
