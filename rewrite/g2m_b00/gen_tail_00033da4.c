/* GT PSP EBOOT 0x00033da4 - true tail call to 0x00033bec. */
#include "g2m_b00.h"

u32 gen_tail_00033da4(void)
{
    return gen_tailcallee_00033da4_00033bec(GT_LOAD_P(void, gen_ptr_004debf8));
}
