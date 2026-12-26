/* GT PSP EBOOT 0x001bf8b0 - true tail call to 0x001bf7b0. */
#include "g2m_b06.h"

u32 gen_tail_001bf8b0(void)
{
    return gen_tailcallee_001bf8b0_001bf7b0(GT_LOAD_P(void, gen_ptr_004f0e40));
}
