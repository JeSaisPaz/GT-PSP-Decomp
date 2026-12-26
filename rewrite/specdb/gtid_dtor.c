/* GT PSP EBOOT 0x00133e4c - GTID destructor: free the loaded index buffer. */
#include "specdb.h"

void gtid_dtor(GtSpecIdTable *table)
{
    GT_STORE_P(table->vtbl , specdb_vtable_gtid_004c27d8);
    if (GT_LOAD_P(const u8, table->buffer) == NULL)
        return;
    specdb_free2_thunk((void *)GT_LOAD_P(const u8, table->buffer));
}
