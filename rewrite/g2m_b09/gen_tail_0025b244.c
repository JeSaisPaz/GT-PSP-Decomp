/* GT PSP EBOOT 0x0025b244 - true tail call to 0x0025b0a4. */
#include "g2m_b09.h"

void gen_tail_0025b244(void)
{
    gen_tailcallee_0025b244_0025b0a4(GT_LOAD_P(void, gen_ptr_004fb19c));
}
