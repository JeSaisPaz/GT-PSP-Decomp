/* GT PSP EBOOT 0x000380bc - Return a car's StrDB display name. */
#include "specdb.h"

void mspecdb_get_car_name(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        char buf[256];
        u64 code;
        specdb_fill_car_label_buffer(buf);
        code = mspecdb_helper_37848((GT_PTR32(void) *)argv);
        specdb_core_code_strdb_name((u32)code, (u32)(code >> 32), buf, 0x100);
        specdb_ret_string(ret, buf);
    }
}
