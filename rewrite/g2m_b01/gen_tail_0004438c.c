/* GT PSP EBOOT 0x0004438c - true tail call to 0x00043c90. */
#include "g2m_b01.h"

u32 gen_tail_0004438c(void)
{
    return gen_tailcallee_0004438c_00043c90(GT_LOAD_P(void, gen_ptr_004deca8));
}
