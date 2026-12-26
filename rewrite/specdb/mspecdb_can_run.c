/* GT PSP EBOOT 0x0003cf04 - Test whether a track is runnable under dirt-disable rules. */
#include "specdb.h"

void mspecdb_can_run(void *ret, s32 argc, void *argv)
{
    if (argc >= 2) {
        u64 code = mspecdb_helper_37848((GT_PTR32(void) *)argv);
        u32 flag = specdb_disable_flag_from_code(s_dirt_disable_004984f8, code);
        u32 result = 1;
        if (flag != 0) {
            u64 track = mspecdb_helper_37950((GT_PTR32(void) *)argv + 1);
            u32 field = specdb_field_from_code((u32) track, (u32) (track >> 32));
            if ((u32)(field - 2) < 2)
                result = 0;
        }
        specdb_ret_bool(ret, result);
    }
}
