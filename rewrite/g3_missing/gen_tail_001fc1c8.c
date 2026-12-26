/* GT PSP EBOOT 0x001fc1c8 - true tail call to 0x001fc010. */
#include "g3_missing.h"

u32 gen_tail_001fc1c8(void)
{
    return gen_tailcallee_001fc1c8_001fc010(GT_LOAD_P(void, gen_ptr_004f1c70));
}
