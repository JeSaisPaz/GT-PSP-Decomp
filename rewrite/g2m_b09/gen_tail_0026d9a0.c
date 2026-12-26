/* GT PSP EBOOT 0x0026d9a0 - true tail call to 0x0026d844. */
#include "g2m_b09.h"

u32 gen_tail_0026d9a0(void)
{
    return gen_tailcallee_0026d9a0_0026d844(GT_LOAD_P(void, gen_ptr_004fb398));
}
