/* GT PSP EBOOT 0x003a20b4 - true tail call to 0x0008254c. */
#include "g3_missing.h"

void gen_tail_003a20b4(u32 value, void *value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_003a20b4_0008254c(value, value2);
    return;
}
