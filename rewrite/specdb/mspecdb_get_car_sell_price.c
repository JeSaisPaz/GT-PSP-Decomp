/* GT PSP EBOOT 0x00039988 - Return a car's sell price. */
#include "specdb.h"

void mspecdb_get_car_sell_price(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        u64 code = mspecdb_helper_37848((GT_PTR32(void) *)argv);
        specdb_ret_int(ret, specdb_sell_from_code((u32) code, (u32) (code >> 32)));
    }
}
