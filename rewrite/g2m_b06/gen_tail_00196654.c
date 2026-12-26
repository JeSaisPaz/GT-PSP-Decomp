/* GT PSP EBOOT 0x00196654 - true tail call to 0x00196540. */
#include "g2m_b06.h"

u32 gen_tail_00196654(void)
{
    return gen_tailcallee_00196654_00196540(GT_LOAD_P(void, gen_ptr_004f05e4));
}
