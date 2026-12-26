/* GT PSP EBOOT 0x002403d4 - true tail call to 0x002402dc. */
#include "g2m_b09.h"

u32 gen_tail_002403d4(void)
{
    return gen_tailcallee_002403d4_002402dc(GT_LOAD_P(void, gen_ptr_004f2894));
}
