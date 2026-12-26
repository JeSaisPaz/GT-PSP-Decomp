/* GT PSP EBOOT 0x0019948c - flag pred b. */
#include "c2r3_hb210.h"
u32 r3h210_0019948c_flag_pred_b(const void *self, s32 value)
{
    u32 flag = r3_hb210_flag_001993cc(self);
    if (flag == 0) {
        if (value == 0xff54)
            return 1;
        if (value < 0xff55) {
            if ((u32)value - 0xfee6u < 2u)
                return 1;
            return 0;
        }
        if (value == 0xff99)
            return 1;
        return 0;
    }
    if (value == 0xfee7)
        return 1;
    if (value < 0xfee8) {
        if (value == 0xfee5)
            return 1;
        return 0;
    }
    if (value == 0xff53 || value == 0xff98)
        return 1;
    return 0;
}
