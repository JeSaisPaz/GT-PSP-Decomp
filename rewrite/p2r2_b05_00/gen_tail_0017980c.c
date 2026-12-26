/* GT PSP EBOOT 0x0017980c - true tail call to 0x001bfd4c. */
#include "p2r2_b05_00.h"

void gen_tail_0017980c(void *value, float fvalue2)
{
    (void)value;
    (void)fvalue2;
    gen_tailcallee_0017980c_001bfd4c(fvalue2, ((void *)value + 20));
    return;
}
