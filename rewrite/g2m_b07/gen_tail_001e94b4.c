/* GT PSP EBOOT 0x001e94b4 - true tail call to 0x001e93d4. */
#include "g2m_b07.h"

u32 gen_tail_001e94b4(void)
{
    return gen_tailcallee_001e94b4_001e93d4(GT_LOAD_P(void, gen_ptr_004f179c));
}
