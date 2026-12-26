/* GT PSP EBOOT 0x00134f18 - Release the GTST v2 loaded .tbi buffer. */
#include "specdb.h"

void gtst_v2_release_file(GtSpecTbiTable *table)
{
    if (GT_LOAD_P(const u8, table->file) != NULL) {
        gt_free((void *)GT_LOAD_P(const u8, table->file));
        GT_STORE_P(table->file , NULL);
    }
}
