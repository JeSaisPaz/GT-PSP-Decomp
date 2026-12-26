/* GT PSP EBOOT 0x0022add8 - true tail call to 0x0022a8cc. */
#include "g2m_b08.h"

u32 gen_tail_0022add8(void)
{
    return gen_tailcallee_0022add8_0022a8cc(GT_LOAD_P(void, gen_ptr_004f2640));
}
