/* GT PSP EBOOT 0x00037d04 - Return the number of car labels. */
#include "specdb.h"

void mspecdb_get_car_label_count(void *ret, s32 argc, void *argv)
{
    (void)argc;
    (void)argv;
    specdb_ret_int(ret, specdb_core_count_table0());
}
