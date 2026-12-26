/* GT PSP EBOOT 0x0003ecac - true tail call to 0x0003e9a0. */
#include "g2m_b00.h"

u32 gen_tail_0003ecac(void)
{
    return gen_tailcallee_0003ecac_0003e9a0(GT_LOAD_P(void, gen_ptr_004dec38));
}
