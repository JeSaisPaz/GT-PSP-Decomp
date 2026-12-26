/* GT PSP EBOOT 0x001338d4 - Set the language from a platform id and reload all tables for
 * the given version directory. */
#include "specdb.h"

void specdb_set_language(GtSpecDb *db, s32 platform_id, const char *dir)
{
    const char *name = specdb_system_language_name(db, platform_id);
    specdb_language_select(db, name);
    specdb_reload_language_tables(db, dir);
}
