/* GT PSP EBOOT 0x00239710 - true tail call to 0x003078cc. */
#include "gen_save_23.h"

void gen_tail_00239710(void *value, u32 value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_00239710_003078cc(value, value2);
    return;
}
