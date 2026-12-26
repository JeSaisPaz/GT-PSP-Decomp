/* GT PSP EBOOT 0x0043ca80 - binary-searches a pointer array, returning the insertion position */
#include "r8u_special.h"

extern s32 r8u_call_00331fd8(u32 p0, u32 p1);

GT_PTR32(u32) *r8u_fn_0043ca80(GT_PTR32(u32) *self, GT_PTR32(u32) *end, R8uValue0043ca80 *third)
{
    s32 count = (s32)(end - self);

    if (0 < count) {
        u32 key = third->f_0;
        s32 half = (s32)((u8 *)end - (u8 *)self) >> 3;
        do {
            s32 cmp = r8u_call_00331fd8(*GT_LOAD_P(u32, self[half]), key);
            s32 rest = count - half;

            count = half;
            if (cmp < 0) {
                self = self + half + 1;
                count = rest - 1;
            }
            half = count >> 1;
        } while (0 < count);
    }
    return self;
}
