/* GT PSP EBOOT 0x00277420 - true tail call to 0x00277358. */
#include "g2m_b09.h"

void gen_tail_00277420(void)
{
    gen_tailcallee_00277420_00277358(GT_LOAD_P(void, gen_ptr_004fb428));
}
