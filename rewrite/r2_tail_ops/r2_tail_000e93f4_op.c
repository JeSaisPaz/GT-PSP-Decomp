/* GT PSP EBOOT 0x000e93f4 - adapted tail operation */
#include "r2_tail_ops.h"
s32 r2_tail_000e93f4_op(u32 value, u32 value_b)
{
    s32 value_c;
    s32 value_d;
    u32 value_e;
    s32 value_f;
    s32 value_g;
    u8 flag[48];
    (void)value;
    value_g = 0;
    value_c = r2_ext_000d06b8(value_b);
    r2_ext_00305264(flag);
    value_f = 0;
    if (0 < value_c) {
        do {
            value_f = value_f + 1;
            value_d = r2_ext_000d0768(value_b, flag, 0xffffffff);
            if (value_d == 0) break;
            value_e = r2_ext_00305314();
            value_d = r2_ext_00305c78(value_e, flag);
            value_g = value_g + (u32)(value_d == 0);
        } while (value_c != value_f);
    }
    r2_ext_00305290();
    return value_g == 0;
}
