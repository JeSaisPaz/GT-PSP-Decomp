/* GT PSP EBOOT 0x0017a21c - true tail call to 0x0017a0ac. */
#include "g2m_b05.h"

u32 gen_tail_0017a21c(void)
{
    return gen_tailcallee_0017a21c_0017a0ac(GT_LOAD_P(void, gen_ptr_004f00bc));
}
