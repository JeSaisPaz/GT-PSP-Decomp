/* GT PSP EBOOT 0x001797fc - true tail call to 0x001bfdf0. */
#include "p2r2_b05_00.h"

void gen_tail_001797fc(void *value, float fvalue2)
{
    (void)value;
    (void)fvalue2;
    gen_tailcallee_001797fc_001bfdf0(fvalue2, ((void *)value + 20));
    return;
}
