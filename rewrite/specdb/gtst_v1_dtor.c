/* GT PSP EBOOT 0x00133b8c - GTST v1 destructor: free the loaded buffer. */
#include "specdb.h"

void gtst_v1_dtor(GtSpecStrTable *table)
{
    GT_STORE_P(table->vtbl , specdb_vtable_gtst_v1_004c27c8);
    if (GT_LOAD_P(const u8, table->buffer) == NULL)
        return;
    specdb_free2_thunk((void *)GT_LOAD_P(const u8, table->buffer));
}
