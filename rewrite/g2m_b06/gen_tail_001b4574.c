/* GT PSP EBOOT 0x001b4574 - true tail call to 0x001b437c. */
#include "g2m_b06.h"

u32 gen_tail_001b4574(void)
{
    return gen_tailcallee_001b4574_001b437c(GT_LOAD_P(void, gen_ptr_004f0c00));
}
