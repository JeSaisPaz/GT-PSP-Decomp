/* GT PSP EBOOT 0x001f9f74 - true tail call to 0x001f9e5c. */
#include "g2m_b07.h"

u32 gen_tail_001f9f74(void)
{
    return gen_tailcallee_001f9f74_001f9e5c(GT_LOAD_P(void, gen_ptr_004f1bbc));
}
