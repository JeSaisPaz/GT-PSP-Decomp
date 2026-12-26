/* GT PSP EBOOT 0x00448918 - true tail call to 0x0030e174. */
#include "g2m_b17.h"

u32 gen_tail_00448918(GenTailObj_00448918 *value)
{
    (void)value;
    return gen_tailcallee_00448918_0030e174(((void *)value + -160));
}
