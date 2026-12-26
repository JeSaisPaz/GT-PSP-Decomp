/* GT PSP EBOOT 0x00059ee8 - true tail call to 0x00059e94. */
#include "g2m_b01.h"

u32 gen_tail_00059ee8(u32 value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    return gen_tailcallee_00059ee8_00059e94(value, value2, value3);
}
