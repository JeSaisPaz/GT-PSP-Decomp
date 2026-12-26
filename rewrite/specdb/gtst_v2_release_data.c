/* GT PSP EBOOT 0x00134f50 - Release the GTST v2 external .tbd data buffer. */
#include "specdb.h"

void gtst_v2_release_data(GtSpecTbiTable *table)
{
    if (GT_LOAD_P(u8, table->data_blob) != NULL) {
        gt_free(GT_LOAD_P(u8, table->data_blob));
        GT_STORE_P(table->data_blob , NULL);
    }
}
