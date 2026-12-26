/* GT PSP EBOOT 0x001f2268 - true tail call to 0x0020bec8. */
#include "b07_proj_03.h"

u32 gen_tail_001f2268(void *value, u32 value2)
{
    (void)value;
    (void)value2;
    return gen_tailcallee_001f2268_0020bec8(value, value2);
}
