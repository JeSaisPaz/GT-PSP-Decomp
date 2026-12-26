/* GT PSP EBOOT 0x00132d20 - SpecDB constructor/reset (same layout initialisation as 0x132c84). */
#include "specdb.h"

void specdb_ctor_reset(GtSpecDb *db)
{
    s32 i;

    GT_STORE_P(db->vtbl , specdb_vtable_004c27b8);
    gtst_v2_ctor2(&db->parts_info);
    gtst_v2_ctor2(&db->race_info);
    db->language = -1;
    db->total_size = 0;
    for (i = 0; i < GT_SPECDB_TABLES; i++) {
        GT_STORE_P(db->id_tables[i] , NULL);
        GT_STORE_P(db->data_tables[i] , NULL);
    }
    GT_STORE_P(db->unistr , NULL);
    GT_STORE_P(db->strdb , NULL);
    db->path[0] = 's';
    db->path[1] = 'p';
    db->path[2] = 'e';
    db->path[3] = 'c';
    db->path[4] = 'd';
    db->path[5] = 'b';
    db->path[6] = '/';
    db->path[7] = '\0';
}
