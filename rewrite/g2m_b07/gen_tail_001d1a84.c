/* GT PSP EBOOT 0x001d1a84 - true tail call to 0x001d1970. */
#include "g2m_b07.h"

u32 gen_tail_001d1a84(void)
{
    return gen_tailcallee_001d1a84_001d1970(GT_LOAD_P(void, gen_ptr_004f11a8));
}
