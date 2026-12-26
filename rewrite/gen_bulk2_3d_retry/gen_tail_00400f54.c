/* GT PSP EBOOT 0x00400f54 - true tail call to 0x001d4c20. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_00400f54(void *value)
{
    (void)value;
    return gen_tailcallee_00400f54_001d4c20(((void *)value + -56));
}
