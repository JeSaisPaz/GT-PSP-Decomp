/* GT PSP EBOOT 0x00232de0 - true tail call to 0x003447b8. */
#include "gen_save_23.h"

void gen_tail_00232de0(void *value)
{
    (void)value;
    gen_tailcallee_00232de0_003447b8(((void *)value + 20));
    return;
}
