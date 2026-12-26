/* GT PSP EBOOT 0x00190f84 - true tail call to 0x00190e6c. */
#include "g2m_b06.h"

u32 gen_tail_00190f84(void)
{
    return gen_tailcallee_00190f84_00190e6c(GT_LOAD_P(void, gen_ptr_004f0468));
}
