/* GT PSP EBOOT 0x001d13b0 - true tail call to 0x001d12d0. */
#include "g2m_b07.h"

u32 gen_tail_001d13b0(void)
{
    return gen_tailcallee_001d13b0_001d12d0(GT_LOAD_P(void, gen_ptr_004f118c));
}
