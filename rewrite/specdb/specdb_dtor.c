/* GT PSP EBOOT 0x00132df4 - SpecDB destructor: delete every GTID index and GTDB table,
 * the two GTST v1 string tables, and tear down the two GTST v2 objects. */
#include "specdb.h"

u32 specdb_dtor(GtSpecDb *db)
{
    s32 i;
    GtSpecIdTable *id;
    GtSpecDataTable *data;

    GT_STORE_P(db->vtbl , specdb_vtable_004c27b8);
    for (i = 0; i < GT_SPECDB_TABLES; i++) {
        id = GT_LOAD_P(GtSpecIdTable, db->id_tables[i]);
        if (id != NULL)
            GT_LOAD_FN(GtFn_GtSpecVtbl_delete_fn, GT_LOAD_P(const GtSpecVtbl, id->vtbl)->delete_fn)(id);
        data = GT_LOAD_P(GtSpecDataTable, db->data_tables[i]);
        if (data != NULL)
            GT_LOAD_FN(GtFn_GtSpecVtbl_delete_fn, GT_LOAD_P(const GtSpecVtbl, data->vtbl)->delete_fn)(data);
    }
    if (GT_LOAD_P(GtSpecStrTable, db->unistr) != NULL)
        GT_LOAD_FN(GtFn_GtSpecVtbl_delete_fn, GT_LOAD_P(const GtSpecVtbl, GT_LOAD_P(GtSpecStrTable, db->unistr)->vtbl)->delete_fn)(GT_LOAD_P(GtSpecStrTable, db->unistr));
    if (GT_LOAD_P(GtSpecStrTable, db->strdb) != NULL)
        GT_LOAD_FN(GtFn_GtSpecVtbl_delete_fn, GT_LOAD_P(const GtSpecVtbl, GT_LOAD_P(GtSpecStrTable, db->strdb)->vtbl)->delete_fn)(GT_LOAD_P(GtSpecStrTable, db->strdb));
    gtst_v2_dtor2(&db->race_info);
    return gtst_v2_dtor2(&db->parts_info);
}
