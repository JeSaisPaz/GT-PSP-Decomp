/* GT PSP EBOOT 0x001797f4 - true tail call to 0x001bfda8. */
#include "p2r2_b05_00.h"

void gen_tail_001797f4(GenTailObj_001797f4 *value, float x, float y)
{
    (void)value;
    gen_tailcallee_001797f4_001bfda8(((void *)value + 20), x, y);
    return;
}
