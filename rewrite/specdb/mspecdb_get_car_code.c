/* GT PSP EBOOT 0x00037f90 - Return a car code object for an argument. */
#include "specdb.h"

void mspecdb_get_car_code(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        u64 code = mspecdb_helper_37848((GT_PTR32(void) *)argv);
        specdb_ret_u64(ret, code);
    }
}
