/* GT PSP EBOOT 0x00006a04 - true tail call to 0x00006924. */
#include "g2m_b00.h"

u32 gen_tail_00006a04(void)
{
    return gen_tailcallee_00006a04_00006924(GT_LOAD_P(void, gen_ptr_004de95c));
}
