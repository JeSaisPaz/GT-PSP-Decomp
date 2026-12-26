/* GT PSP EBOOT 0x00448900 - true tail call to 0x0030e124. */
#include "g2m_b17.h"

u32 gen_tail_00448900(GenTailObj_00448900 *value)
{
    (void)value;
    return gen_tailcallee_00448900_0030e124(((void *)value + -160));
}
