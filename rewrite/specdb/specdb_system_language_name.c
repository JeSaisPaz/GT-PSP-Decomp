/* GT PSP EBOOT 0x0013241c - Map a platform language id to a SpecDB language name. */
#include "specdb.h"

const char *specdb_system_language_name(GtSpecDb *db, s32 language_id)
{
    s32 index;
    s32 id;

    (void)db;
    if (specdb_language_override_004d9dac == -1)
        return GT_LOAD_P(const char, specdb_system_languages_004d9db0[0].name);
    index = 0;
    if (specdb_language_override_004d9dac != language_id) {
        id = specdb_system_languages_004d9db0[0].id;
        for (;;) {
            index++;
            if (id == -1)
                return GT_LOAD_P(const char, specdb_system_languages_004d9db0[0].name);
            if (id == language_id)
                break;
            id = specdb_system_languages_004d9db0[index].id;
        }
    }
    return GT_LOAD_P(const char, specdb_system_languages_004d9db0[index].name);
}
