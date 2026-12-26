/* GT PSP EBOOT 0x00008838 - true tail call to 0x00008584. */
#include "g2m_b00.h"

u32 gen_tail_00008838(u32 value, u32 value2, u32 value3, u32 value4)
{
    (void)value;
    (void)value2;
    (void)value3;
    (void)value4;
    return gen_tailcallee_00008838_00008584(value, value2, value3, value4);
}
