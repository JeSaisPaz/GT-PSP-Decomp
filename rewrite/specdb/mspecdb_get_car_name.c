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
#if !GT_GUEST_LAYOUT
        {
            /* A car of a mod that is not there has no name of its own (runtime/mod/tables/garage_park.hpp). */
            u32 gt_native_garage(u32 op, const void *object, const void *in, u32 in_size, const void *vacant, void *out);
            u32 words[2] = {(u32)code, (u32)(code >> 32)};
            gt_native_garage(6, 0, words, sizeof words, 0, buf);
        }
#endif
        specdb_ret_string(ret, buf);
    }
}
