/* GT PSP EBOOT 0x00037aa0 - Return the active SpecDB directory path. */
#include "specdb.h"

void mspecdb_get_version_dir(void *ret, s32 argc, void *argv)
{
    (void)argc;
    (void)argv;
    specdb_ret_string(ret, specdb_core_path());
}
