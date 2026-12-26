/* GT PSP EBOOT 0x000e4518 - set a track state flag and forward the tail update */
#include "r2_tail_ops.h"
void r2_tail_000e4518_op(R2TailTrackObj *obj, u32 mode_word)
{
    u8 mode = (u8) mode_word;
    if (obj->flag_56 == 0)
        r2_ext_000cc8b8(obj->part_30, mode);
    r2_ext_000e44b8(obj, mode, -1, -1);
}
