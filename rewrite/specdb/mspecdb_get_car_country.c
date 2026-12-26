/* GT PSP EBOOT 0x00039800 - Return a car's country name. */
#include "specdb.h"

void mspecdb_get_car_country(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        u64 code = mspecdb_helper_37848((GT_PTR32(void) *)argv);
        u32 id = specdb_country_from_code((u32) code, (u32) (code >> 32));
        specdb_ret_string(ret, specdb_country_name_from_id(id));
    }
}
