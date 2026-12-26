/* GT PSP EBOOT 0x0017b128 - true tail call to 0x0017abcc. */
#include "g2m_b05.h"

u32 gen_tail_0017b128(void)
{
    return gen_tailcallee_0017b128_0017abcc(GT_LOAD_P(void, gen_ptr_004f00e8));
}
