/* GT PSP EBOOT 0x0003b8e8 - Return a race-set course's maximum entry count. */
#include "specdb.h"

void mspecdb_get_course_max_entry(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        u64 code = mspecdb_helper_37950((GT_PTR32(void) *)argv);
        specdb_ret_int(ret, specdb_flag_from_code((u32) code, (u32) (code >> 32)));
    }
}
