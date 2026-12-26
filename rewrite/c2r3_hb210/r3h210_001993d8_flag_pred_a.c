/* GT PSP EBOOT 0x001993d8 - flag pred a. */
#include "c2r3_hb210.h"
u32 r3h210_001993d8_flag_pred_a(const void *self, s32 value)
{
    u32 flag = r3_hb210_flag_001993cc(self);
    if (flag == 0) {
        if (value == 0xff52)
            return 1;
        if (value < 0xff53) {
            if ((u32)value - 0xfee4u < 2u)
                return 1;
            return 0;
        }
        if (value == 0xff97)
            return 1;
        return 0;
    }
    if (value == 0xfee6)
        return 1;
    if (value < 0xfee7) {
        if (value == 0xfee4)
            return 1;
        return 0;
    }
    if (value == 0xff51 || value == 0xff96)
        return 1;
    return 0;
}
