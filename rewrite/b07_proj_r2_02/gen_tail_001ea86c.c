/* GT PSP EBOOT 0x001ea86c - true tail call to 0x001ea49c. */
#include "b07_proj_r2_02.h"

void gen_tail_001ea86c(u32 value, void *value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_001ea86c_001ea49c(value, value2);
    return;
}
