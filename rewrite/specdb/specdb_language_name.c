/* GT PSP EBOOT 0x001326fc - Current SpecDB language name string. */
#include "specdb.h"

const char *specdb_language_name(GtSpecDb *db)
{
    return GT_LOAD_P(const char, specdb_language_names_004d9e0c[db->language]);
}
