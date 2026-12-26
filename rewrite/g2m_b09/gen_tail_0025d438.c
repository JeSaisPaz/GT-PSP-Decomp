/* GT PSP EBOOT 0x0025d438 - true tail call to 0x0025d310. */
#include "g2m_b09.h"

u32 gen_tail_0025d438(void)
{
    return gen_tailcallee_0025d438_0025d310(GT_LOAD_P(void, gen_ptr_004fb1d4));
}
