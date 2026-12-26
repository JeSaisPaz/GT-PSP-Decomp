/* GT PSP EBOOT 0x0003cfa8 - Test whether a course is a dirt/drivable-offroad track. */
#include "specdb.h"

void mspecdb_is_dirt(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        u64 code = mspecdb_helper_37950((GT_PTR32(void) *)argv);
        u32 field = specdb_field_from_code((u32) code, (u32) (code >> 32));
        specdb_ret_bool(ret, (field - 2) < 2);
    }
}
