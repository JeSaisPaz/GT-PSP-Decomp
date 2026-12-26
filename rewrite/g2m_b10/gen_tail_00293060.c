/* GT PSP EBOOT 0x00293060 - true tail call to 0x00292ec0. */
#include "g2m_b10.h"

void gen_tail_00293060(void)
{
    gen_tailcallee_00293060_00292ec0(GT_LOAD_P(void, gen_ptr_004fb680));
}
