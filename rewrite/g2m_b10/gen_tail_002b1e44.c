/* GT PSP EBOOT 0x002b1e44 - true tail call to 0x002b1b2c. */
#include "g2m_b10.h"

u32 gen_tail_002b1e44(void)
{
    return gen_tailcallee_002b1e44_002b1b2c(GT_LOAD_P(void, gen_ptr_004fb948));
}
