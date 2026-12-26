/* GT PSP EBOOT 0x004579a4 - bounded string/copy helper wrapper around 0x0045542c */
#include "r8u_special.h"

extern u8 *r8u_call_0045542c(u8 *dst, s8 ch, u8 *src, s32 count, u8 *start, u8 *end);
extern void r8u_call_00375a88(void *dst, void *src, u32 len);

void r8u_fn_004579a4(u32 unused1, u8 *str, s32 count, s8 ch, u8 *range_end,
                     u8 *out, u8 *range_start, R8uOut004579a4 *out_ptr)
{
    s32 delta = (s32)(range_end - range_start);
    u8 *end;
    s32 result;

    (void)unused1;
    if (range_end == 0)
        delta = out_ptr->f_0;
    end = r8u_call_0045542c(out, ch, str, count, range_start, range_start + delta);
    result = (s32)(end - out);
    if (range_end != 0) {
        r8u_call_00375a88(end, range_end, (u32)(out_ptr->f_0 - delta));
        result += out_ptr->f_0 - delta;
    }
    out_ptr->f_0 = result;
}
