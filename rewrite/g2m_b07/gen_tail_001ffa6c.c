/* GT PSP EBOOT 0x001ffa6c - true tail call to 0x001ff98c. */
#include "g2m_b07.h"

u32 gen_tail_001ffa6c(void)
{
    return gen_tailcallee_001ffa6c_001ff98c(GT_LOAD_P(void, gen_ptr_004f1d70));
}
