/* GT PSP EBOOT 0x001323bc - Destroy the global SpecDB singleton via its virtual delete. */
#include "specdb.h"

void specdb_destroy_global(void)
{
    GtSpecDb *db = GT_LOAD_P(GtSpecDb, specdb_singleton_004ee98c);
    if (db != NULL)
        GT_LOAD_FN(GtFn_GtSpecVtbl_delete_fn, GT_LOAD_P(const GtSpecVtbl, db->vtbl)->delete_fn)(db);
    GT_STORE_P(specdb_singleton_004ee98c , NULL);
}
