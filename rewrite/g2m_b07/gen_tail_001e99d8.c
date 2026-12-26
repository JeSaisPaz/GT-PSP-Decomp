/* GT PSP EBOOT 0x001e99d8 - true tail call to 0x001e98f8. */
#include "g2m_b07.h"

u32 gen_tail_001e99d8(void)
{
    return gen_tailcallee_001e99d8_001e98f8(GT_LOAD_P(void, gen_ptr_004f17b8));
}
