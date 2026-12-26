/* GT PSP EBOOT 0x001f92b4 - true tail call to 0x001f91bc. */
#include "g3_missing.h"

u32 gen_tail_001f92b4(void)
{
    return gen_tailcallee_001f92b4_001f91bc(GT_LOAD_P(void, gen_ptr_004f1b88));
}
