/* GT PSP EBOOT 0x0025e170 - true tail call to 0x0025e010. */
#include "g2m_b09.h"

u32 gen_tail_0025e170(void)
{
    return gen_tailcallee_0025e170_0025e010(GT_LOAD_P(void, gen_ptr_004fb1f4));
}
