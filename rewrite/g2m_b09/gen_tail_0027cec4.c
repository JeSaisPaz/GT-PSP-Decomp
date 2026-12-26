/* GT PSP EBOOT 0x0027cec4 - true tail call to 0x0027cd88. */
#include "g2m_b09.h"

u32 gen_tail_0027cec4(void)
{
    return gen_tailcallee_0027cec4_0027cd88(GT_LOAD_P(void, gen_ptr_004fb490));
}
