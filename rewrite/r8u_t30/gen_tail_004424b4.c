/* GT PSP EBOOT 0x004424b4 - true tail call to 0x004424ac. */
#include "r8u_t30.h"

u32 gen_tail_004424b4(u32 value, void *object2)
{
    (void)value;
    return gen_tailcallee_004424b4_004424ac(value, object2);
}
