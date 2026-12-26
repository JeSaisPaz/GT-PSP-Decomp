/* GT PSP EBOOT 0x000a75d0 - prepare segment pair for the pose routine */
#include "r2_rem_ops.h"
void r2_rem_000a75d0_op(R2RemSegment *self, u32 value_a, u32 value_b)
{
    s32 word0;
    s32 word1;
    struct { u8 unused[48]; s32 word0; s32 word1; } hit; /* sp+20, the callee fills the two words */
    R2RemSegmentOut midpoint;
    u32 pair[2];
    s32 result;
    if (self->state_14 >= 0) {
        word0 = self->flag_10;
        word1 = self->state_14;
    } else {
        midpoint.a = (self->a_0 + self->c_8) * 0.5f;
        midpoint.b = self->offset_18 + 1.0f;
        midpoint.c = (self->b_4 + self->d_c) * 0.5f;
        hit.word0 = 0;
        hit.word1 = -1;
        result = r2_ext_call_000f6b84(GT_LOAD_P(void, self->object_1c), &hit, &midpoint);
        if (result == 0) {
            return;
        }
        word0 = hit.word0;
        word1 = hit.word1;
    }
    pair[0] = (u32)word0;
    pair[1] = (u32)word1;
    r2_ext_call_000f6ce8(GT_LOAD_P(void, self->object_1c), pair, value_a, value_b,
                         self->a_0, self->b_4, self->c_8, self->d_c);
    return;
}
