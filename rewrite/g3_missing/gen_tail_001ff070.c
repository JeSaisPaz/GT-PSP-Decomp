/* GT PSP EBOOT 0x001ff070 - true tail call to 0x001fed70. */
#include "g3_missing.h"

u32 gen_tail_001ff070(void)
{
    return gen_tailcallee_001ff070_001fed70(GT_LOAD_P(void, gen_ptr_004f1ccc));
}
