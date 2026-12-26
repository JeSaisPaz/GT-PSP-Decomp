/* GT PSP EBOOT 0x001bcd9c - true tail call to 0x001bc9ac. */
#include "g2m_b06.h"

u32 gen_tail_001bcd9c(void)
{
    return gen_tailcallee_001bcd9c_001bc9ac(GT_LOAD_P(void, gen_ptr_004f0d74));
}
