/* GT PSP EBOOT 0x001af58c - true tail call to 0x003447b8. */
#include "p2_b06_00.h"

void gen_tail_001af58c(void *value)
{
    (void)value;
    gen_tailcallee_001af58c_003447b8(((void *)value + 288));
    return;
}
