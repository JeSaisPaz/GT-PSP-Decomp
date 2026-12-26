/* GT PSP EBOOT 0x001bd758 - true tail call to 0x0020bec8. */
#include "p2_b06_01.h"

u32 gen_tail_001bd758(void *value, u32 value2)
{
    (void)value;
    (void)value2;
    return gen_tailcallee_001bd758_0020bec8(value, value2);
}
