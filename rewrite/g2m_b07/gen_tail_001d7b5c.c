/* GT PSP EBOOT 0x001d7b5c - true tail call to 0x001d77d0. */
#include "g2m_b07.h"

u32 gen_tail_001d7b5c(void)
{
    return gen_tailcallee_001d7b5c_001d77d0(GT_LOAD_P(void, gen_ptr_004f1330));
}
