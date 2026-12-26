/* GT PSP EBOOT 0x0023c850 - true tail call to 0x0023c76c. */
#include "g2m_b08.h"

u32 gen_tail_0023c850(void)
{
    return gen_tailcallee_0023c850_0023c76c(GT_LOAD_P(void, gen_ptr_004f2828));
}
