/* GT PSP EBOOT 0x000d5c70 - adapted tail operation */
#include "r2_tail_ops.h"
#if !defined(__mips__)
extern u32 gt_race_clock_part; /* runtime/native/race_hooks.c: a mod's slow motion, 0 without one */
#else
#define gt_race_clock_part 0u
#endif
u64 r2_tail_000d5c70_op(R2TailObjM *self)
{
    s64 pair;
    if ((s32)self->u32_640 == 0) {
        pair = (u64)self->u32_98 * 0x32 + gt_race_clock_part;
        return r2_ext_0036c2b4((s32)pair, (s32)((u64)pair >> 0x20), 3, 0);
    }
    return r2_ext_000e03a8((s32)self->u32_640, self->u8_5b5, 3, 0);
}
