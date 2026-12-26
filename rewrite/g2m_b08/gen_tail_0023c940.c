/* GT PSP EBOOT 0x0023c940 - true tail call to 0x0023c85c. */
#include "g2m_b08.h"

u32 gen_tail_0023c940(void)
{
    return gen_tailcallee_0023c940_0023c85c(GT_LOAD_P(void, gen_ptr_004f2840));
}
