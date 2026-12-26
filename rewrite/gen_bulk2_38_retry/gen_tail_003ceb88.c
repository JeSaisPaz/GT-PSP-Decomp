/* GT PSP EBOOT 0x003ceb88 - true tail call to 0x003ceb90. */
#include "gen_bulk2_38_retry.h"

void gen_tail_003ceb88(void *value)
{
    (void)value;
    gen_tailcallee_003ceb88_003ceb90(((void *)value + -4));
    return;
}
