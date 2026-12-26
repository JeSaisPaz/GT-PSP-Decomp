/* GT PSP EBOOT 0x002dfd30 - repeat count times: accumulate fn result as two decimal nibbles. */
#include "r6_scene.h"

s32 r6_scene_digit_accum(R6SceneMemberFnU32 *self, s32 count)
{
    s32 result = 0;

    while (count > 0) {
        u32 value = GT_LOAD_FN(GtFn_R6SceneMemberFnU32_fn, self->fn)(self);
        count--;
        result = result * 100 + ((s32)value >> 4) * 10 + (s32)(value & 0xfu);
    }
    return result;
}
