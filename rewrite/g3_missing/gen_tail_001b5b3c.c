/* GT PSP EBOOT 0x001b5b3c - true tail call to 0x001b59e4. */
#include "g3_missing.h"

u32 gen_tail_001b5b3c(void)
{
    return gen_tailcallee_001b5b3c_001b59e4(GT_LOAD_P(void, gen_ptr_004f0c7c));
}
