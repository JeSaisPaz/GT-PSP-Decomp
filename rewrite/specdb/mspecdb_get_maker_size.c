/* GT PSP EBOOT 0x0003c278 - Return the maker table size. */
#include "specdb.h"

void mspecdb_get_maker_size(void *ret, s32 argc, void *argv)
{
    u32 count = 0;
    (void)argc;
    (void)argv;
    specdb_maker_table(&count);
    specdb_ret_int(ret, count);
}
