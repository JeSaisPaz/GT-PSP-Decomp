/* GT PSP EBOOT 0x0040eae8 - true tail call to 0x00204934. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_0040eae8(void *value)
{
    (void)value;
    return gen_tailcallee_0040eae8_00204934(((void *)value + -56));
}
