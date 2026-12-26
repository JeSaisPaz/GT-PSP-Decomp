/* GT PSP EBOOT 0x00133b44 - GTST v1 string table constructor. */
#include "specdb.h"

void gtst_v1_ctor(GtSpecStrTable *table)
{
    GT_STORE_P(table->vtbl , specdb_vtable_gtst_v1_004c27c8);
    GT_STORE_P(table->buffer , NULL);
    table->size = 0xFFFFFFFFu;
}
