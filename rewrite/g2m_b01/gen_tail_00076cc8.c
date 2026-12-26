/* GT PSP EBOOT 0x00076cc8 - true tail call to 0x00076b14. */
#include "g2m_b01.h"

u32 gen_tail_00076cc8(GenTailObj_00076cc8 *value, u32 value2)
{
    (void)value;
    (void)value2;
    return gen_tailcallee_00076cc8_00076b14(value->f_4, value2);
}
