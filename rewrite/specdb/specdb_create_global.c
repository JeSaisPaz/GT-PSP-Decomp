/* GT PSP EBOOT 0x00132dbc - Allocate and publish the global SpecDB singleton. */
#include "specdb.h"

void specdb_create_global(void)
{
    GtSpecDb *db = gt_malloc(0x3ac);
    specdb_ctor_reset(db);
    GT_STORE_P(specdb_singleton_004ee98c , db);
}
