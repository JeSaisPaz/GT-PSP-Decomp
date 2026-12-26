/* GT PSP EBOOT 0x003a0d28 - true tail call to 0x0007c62c. */
#include "g3_missing.h"

void gen_tail_003a0d28(u32 value, void *value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_003a0d28_0007c62c(value, value2);
    return;
}
