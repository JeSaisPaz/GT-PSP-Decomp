/* GT PSP EBOOT 0x001331b0 - Load RaceInfo.tbi into the DB's race_info GTST v2 object and
 * return the indexed file's size. */
#include "specdb.h"

u32 specdb_load_race_info_index(GtSpecDb *db)
{
    char path[256];
    GtSpecFileDesc desc;

    gt_strcpy(path, db->path);
    gt_strcat(path, "RaceInfo.tbi");
    gtst_v2_load_path(&db->race_info, path);
    gt_file_desc_init(&desc);
    gt_file_desc_stat(&desc, path);
    return desc.size;
}
