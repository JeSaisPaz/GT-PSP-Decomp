/* GT PSP EBOOT 0x003ad5dc - true tail call to 0x000af2fc. */
#include "gen_bulk2_38_retry.h"

void gen_tail_003ad5dc(void *value)
{
    (void)value;
    gen_tailcallee_003ad5dc_000af2fc(((void *)value + -4));
    return;
}
