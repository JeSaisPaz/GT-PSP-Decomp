/* GT PSP EBOOT 0x001c39e4 - true tail call to 0x001c3710. */
#include "g3_missing.h"

u32 gen_tail_001c39e4(void)
{
    return gen_tailcallee_001c39e4_001c3710(GT_LOAD_P(void, gen_ptr_004f0e90));
}
