/* GT PSP EBOOT 0x00014c2c - true tail call to 0x00014a04. */
#include "g2m_b00.h"

u32 gen_tail_00014c2c(void)
{
    return gen_tailcallee_00014c2c_00014a04(GT_LOAD_P(void, gen_ptr_004dea94));
}
