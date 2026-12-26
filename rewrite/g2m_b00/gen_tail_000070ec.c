/* GT PSP EBOOT 0x000070ec - true tail call to 0x00006fac. */
#include "g2m_b00.h"

u32 gen_tail_000070ec(void)
{
    return gen_tailcallee_000070ec_00006fac(GT_LOAD_P(void, gen_ptr_004de978));
}
