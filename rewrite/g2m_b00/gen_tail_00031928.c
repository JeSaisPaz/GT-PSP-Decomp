/* GT PSP EBOOT 0x00031928 - true tail call to 0x000317a0. */
#include "g2m_b00.h"

u32 gen_tail_00031928(void)
{
    return gen_tailcallee_00031928_000317a0(GT_LOAD_P(void, gen_ptr_004deba8));
}
