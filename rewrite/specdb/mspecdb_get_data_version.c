/* GT PSP EBOOT 0x00037a58 - Return the SpecDB data version number. */
#include "specdb.h"

void mspecdb_get_data_version(void *ret, s32 argc, void *argv)
{
    (void)argc;
    (void)argv;
    specdb_ret_int(ret, specdb_data_version());
}
