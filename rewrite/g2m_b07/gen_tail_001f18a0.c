/* GT PSP EBOOT 0x001f18a0 - true tail call to 0x001f17a8. */
#include "g2m_b07.h"

u32 gen_tail_001f18a0(void)
{
    return gen_tailcallee_001f18a0_001f17a8(GT_LOAD_P(void, gen_ptr_004f19ac));
}
