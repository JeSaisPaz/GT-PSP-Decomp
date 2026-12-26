/* GT PSP EBOOT 0x001b0fb8 - true tail call to 0x001b0e2c. */
#include "g2m_b06.h"

u32 gen_tail_001b0fb8(void)
{
    return gen_tailcallee_001b0fb8_001b0e2c(GT_LOAD_P(void, gen_ptr_004f0bb8));
}
