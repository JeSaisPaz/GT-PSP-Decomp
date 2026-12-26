/* GT PSP EBOOT 0x0003c780 - Return the tuner table size. */
#include "specdb.h"

void mspecdb_get_tuner_size(void *ret, s32 argc, void *argv)
{
    u32 count = 0;
    (void)argc;
    (void)argv;
    specdb_tuner_table(&count);
    specdb_ret_int(ret, count);
}
