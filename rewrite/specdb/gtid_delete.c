/* GT PSP EBOOT 0x00133e78 - GTID deleting destructor. */
#include "specdb.h"

void gtid_delete(GtSpecIdTable *table)
{
    GT_STORE_P(table->vtbl , specdb_vtable_gtid_004c27d8);
    if (GT_LOAD_P(const u8, table->buffer) != NULL)
        specdb_free2_thunk((void *)GT_LOAD_P(const u8, table->buffer));
    spec_operator_delete(table);
}
