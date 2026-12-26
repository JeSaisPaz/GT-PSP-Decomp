/* GT PSP EBOOT 0x00133e04 - GTID index constructor. */
#include "specdb.h"

void gtid_ctor(GtSpecIdTable *table)
{
    GT_STORE_P(table->vtbl , specdb_vtable_gtid_004c27d8);
    GT_STORE_P(table->buffer , NULL);
    table->size = 0xFFFFFFFFu;
}
