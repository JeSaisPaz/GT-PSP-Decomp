/* GT PSP EBOOT 0x001b60a0 - true tail call to 0x001b5f80. */
#include "g2m_b06.h"

u32 gen_tail_001b60a0(void)
{
    return gen_tailcallee_001b60a0_001b5f80(GT_LOAD_P(void, gen_ptr_004f0cb8));
}
