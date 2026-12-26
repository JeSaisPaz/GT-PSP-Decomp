/* GT PSP EBOOT 0x00133bb8 - GTST v1 deleting destructor. */
#include "specdb.h"

void gtst_v1_delete(GtSpecStrTable *table)
{
    GT_STORE_P(table->vtbl , specdb_vtable_gtst_v1_004c27c8);
    if (GT_LOAD_P(const u8, table->buffer) != NULL)
        specdb_free2_thunk((void *)GT_LOAD_P(const u8, table->buffer));
    spec_operator_delete(table);
}
