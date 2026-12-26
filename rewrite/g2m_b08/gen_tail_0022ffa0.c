/* GT PSP EBOOT 0x0022ffa0 - true tail call to 0x0022fd28. */
#include "g2m_b08.h"

u32 gen_tail_0022ffa0(void)
{
    return gen_tailcallee_0022ffa0_0022fd28(GT_LOAD_P(void, gen_ptr_004f26bc));
}
