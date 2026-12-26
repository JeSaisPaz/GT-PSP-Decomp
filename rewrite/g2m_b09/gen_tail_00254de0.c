/* GT PSP EBOOT 0x00254de0 - true tail call to 0x00254ce8. */
#include "g2m_b09.h"

u32 gen_tail_00254de0(void)
{
    return gen_tailcallee_00254de0_00254ce8(GT_LOAD_P(void, gen_ptr_004f2e40));
}
