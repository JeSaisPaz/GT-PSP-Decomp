/* GT PSP EBOOT 0x001f0500 - true tail call to 0x001f0360. */
#include "g2m_b07.h"

u32 gen_tail_001f0500(void)
{
    return gen_tailcallee_001f0500_001f0360(GT_LOAD_P(void, gen_ptr_004f18ec));
}
