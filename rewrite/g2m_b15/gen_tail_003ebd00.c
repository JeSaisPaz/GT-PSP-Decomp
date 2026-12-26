/* GT PSP EBOOT 0x003ebd00 - true tail call to 0x00184ff8. */
#include "g2m_b15.h"

u32 gen_tail_003ebd00(GenTailObj_003ebd00 *value, u32 value2, u32 value3, u32 value4)
{
    (void)value;
    (void)value2;
    (void)value3;
    return gen_tailcallee_003ebd00_00184ff8(((void *)value + -56), value2, value3, value4);
}
