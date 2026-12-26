/* GT PSP EBOOT 0x00255f14 - true tail call to 0x00255e34. */
#include "g2m_b09.h"

u32 gen_tail_00255f14(void)
{
    return gen_tailcallee_00255f14_00255e34(GT_LOAD_P(void, gen_ptr_004f2e98));
}
