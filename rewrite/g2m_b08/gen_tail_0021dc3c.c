/* GT PSP EBOOT 0x0021dc3c - true tail call to 0x0021daf8. */
#include "g2m_b08.h"

u32 gen_tail_0021dc3c(void)
{
    return gen_tailcallee_0021dc3c_0021daf8(GT_LOAD_P(void, gen_ptr_004f24a0));
}
