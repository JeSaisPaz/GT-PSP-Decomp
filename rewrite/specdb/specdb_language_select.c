/* GT PSP EBOOT 0x00132944 - Resolve a language name to a SpecDB language index; unknown
 * names fall back to "american" (or 0 if "american" is absent). */
#include "specdb.h"

void specdb_language_select(GtSpecDb *db, const char *name)
{
    s32 american = -1;
    s32 i;

    for (i = 0; i < GT_SPECDB_PLATFORMS; i++) {
        const char *candidate = GT_LOAD_P(const char, specdb_language_names_004d9e0c[i]);
        if (gt_strcmp("american", candidate) == 0)
            american = i;
        if (gt_strcmp(name, candidate) == 0) {
            db->language = i;
            return;
        }
    }
    db->language = (american == -1) ? 0 : american;
}
