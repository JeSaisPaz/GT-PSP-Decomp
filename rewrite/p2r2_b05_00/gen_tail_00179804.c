/* GT PSP EBOOT 0x00179804 - true tail call to 0x001bfcf0. */
#include "p2r2_b05_00.h"

void gen_tail_00179804(void *value, float fvalue2)
{
    (void)value;
    (void)fvalue2;
    gen_tailcallee_00179804_001bfcf0(fvalue2, ((void *)value + 20));
    return;
}
