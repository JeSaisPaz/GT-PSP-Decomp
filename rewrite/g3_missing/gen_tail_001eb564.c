/* GT PSP EBOOT 0x001eb564 - true tail call to 0x001eb278. */
#include "g3_missing.h"

u32 gen_tail_001eb564(void)
{
    return gen_tailcallee_001eb564_001eb278(GT_LOAD_P(void, gen_ptr_004f17e4));
}
