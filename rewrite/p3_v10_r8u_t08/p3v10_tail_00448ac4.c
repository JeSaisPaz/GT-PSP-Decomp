/* GT PSP EBOOT 0x00448ac4 - true tail call to 0x0030f358. */
#include "p3_v10_r8u_t08.h"

u32 p3v10_tail_00448ac4(GenTailObj_00448ac4 *value)
{
    (void)value;
    return p3v10_tailcallee_00448ac4_0030f358(((void *)value + -160));
}
