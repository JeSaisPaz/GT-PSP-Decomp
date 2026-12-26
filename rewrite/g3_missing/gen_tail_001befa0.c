/* GT PSP EBOOT 0x001befa0 - true tail call to 0x001bed2c. */
#include "g3_missing.h"

u32 gen_tail_001befa0(void)
{
    return gen_tailcallee_001befa0_001bed2c(GT_LOAD_P(void, gen_ptr_004f0da4));
}
