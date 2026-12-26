/* GT PSP EBOOT 0x00009b3c - true tail call to 0x00009a5c. */
#include "g2m_b00.h"

u32 gen_tail_00009b3c(void)
{
    return gen_tailcallee_00009b3c_00009a5c(GT_LOAD_P(void, gen_ptr_004de9cc));
}
