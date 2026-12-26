/* GT PSP EBOOT 0x00037b48 - Alias for the SpecDB directory getter. */
#include "specdb.h"

void mspecdb_get_data_dir(void *ret, s32 argc, void *argv)
{
    mspecdb_get_version_dir(ret, argc, argv);
}
