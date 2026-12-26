/* GT PSP EBOOT 0x003a1190 - true tail call to 0x0007fb7c. */
#include "g3_missing.h"

void gen_tail_003a1190(u32 value, void *value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_003a1190_0007fb7c(value, value2);
    return;
}
