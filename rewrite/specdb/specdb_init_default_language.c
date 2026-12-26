/* GT PSP EBOOT 0x00132c58 - Initialise the SpecDB path/language from the system language id. */
#include "specdb.h"

void specdb_init_default_language(GtSpecDb *db, s32 platform_id)
{
    const char *name = specdb_system_language_name(db, platform_id);
    specdb_reload_language(db, name);
}
