/* GT PSP EBOOT 0x0005d2b8 - true tail call to 0x0005d168. */
#include "g2m_b01.h"

u32 gen_tail_0005d2b8(u32 value, u32 value2, u32 value3, u32 value4, u32 value5)
{
    (void)value;
    (void)value2;
    (void)value3;
    (void)value4;
    (void)value5;
    return gen_tailcallee_0005d2b8_0005d168(value, value2, value3, value4, value5);
}
