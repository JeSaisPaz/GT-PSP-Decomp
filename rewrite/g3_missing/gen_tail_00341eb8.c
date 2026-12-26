/* GT PSP EBOOT 0x00341eb8 - true tail call to 0x003416d0. */
#include "g3_missing.h"

void gen_tail_00341eb8(void *value, void *value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_00341eb8_003416d0(value2, value);
}
