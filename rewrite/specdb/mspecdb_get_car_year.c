/* GT PSP EBOOT 0x000398c8 - Return a car's model year. */
#include "specdb.h"

void mspecdb_get_car_year(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        u64 code = mspecdb_helper_37848((GT_PTR32(void) *)argv);
        specdb_ret_int(ret, (u32)specdb_year_from_code((u32) code, (u32) (code >> 32)));
    }
}
