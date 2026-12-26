/* GT PSP EBOOT 0x001a8ca0 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001a82a8(float p0, float p1, u32 p2, void * p3, void * p4, u32 p5);

void r8u_fn_001a8ca0(float value, float value2, u32 value3, R8uV001a8ca0_0 * fourth, R8uV001a8ca0_0 * arg_ptr_4, R8uV001a8ca0_2 * arg_ptr_5, u32 value7)
{
    /* sp+0: the cell 0x1a82a8 emits, x0 y0 x1 y1; cells walk the xs (fourth) by ys (arg_ptr_4) grid,
       the last column and row closing at value/value2 */
    float rect[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    /* The EBOOT shifts the byte difference (sra 2); a float-pointer subtraction lets GCC assume a multiple of 4. */
    s32 col_bytes = (s32)((const u8 *)GT_LOAD_P(float, fourth->f_4) - (const u8 *)GT_LOAD_P(float, fourth->f_0));
    s32 row_bytes = (s32)((const u8 *)GT_LOAD_P(float, arg_ptr_4->f_4) - (const u8 *)GT_LOAD_P(float, arg_ptr_4->f_0));
    s32 cols = col_bytes >> 2;
    s32 rows = row_bytes >> 2;
    s32 stride = cols + 1;
    s32 last = (0 < rows) ? rows : 0; /* the closing row runs even with no rows */
    s32 r;
    s32 c;

    for (r = 0; r <= last; r++) {
        rect[0] = 0.0f;
        rect[3] = (r < last) ? value2 * GT_LOAD_P(float, arg_ptr_4->f_0)[r] : value2;
        for (c = 0; c < cols; c++) {
            rect[2] = value * GT_LOAD_P(float, fourth->f_0)[c];
            r8u_call_001a82a8(value, value2, value3, rect, (void *)((u8 *)GT_LOAD_P(void, arg_ptr_5->f_0) + ((r * stride) + c) * 0x10), value7);
            rect[0] = rect[2];
        }
        rect[2] = value;
        r8u_call_001a82a8(value, value2, value3, rect, (void *)((u8 *)GT_LOAD_P(void, arg_ptr_5->f_0) + ((r * stride) + c) * 0x10), value7);
        rect[1] = rect[3];
    }
    return;
}
