/* GT PSP EBOOT 0x00006240 - true tail call to 0x00006130. */
#include "g2m_b00.h"

u32 gen_tail_00006240(void)
{
    return gen_tailcallee_00006240_00006130(GT_LOAD_P(void, gen_ptr_004de940));
}
