/* GT PSP EBOOT 0x00134e50 - Clear GTST v2 file/table pointers. */
#include "specdb.h"

void gtst_v2_clear_ptrs(GtSpecTbiTable *table)
{
    GT_STORE_P(table->lookup_table , NULL);
    GT_STORE_P(table->entries , NULL);
    GT_STORE_P(table->entries_end , NULL);
    GT_STORE_P(table->data_header , NULL);
    GT_STORE_P(table->code_list , NULL);
}
