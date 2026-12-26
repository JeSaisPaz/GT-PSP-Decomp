/* GT PSP EBOOT 0x00132718 - True when the current SpecDB language is Japanese. */
#include "specdb.h"

u32 specdb_is_japanese(GtSpecDb *db)
{
    return gt_strcmp(specdb_language_name(db), "japanese") == 0;
}
