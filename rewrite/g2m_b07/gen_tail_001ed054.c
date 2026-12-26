/* GT PSP EBOOT 0x001ed054 - true tail call to 0x001ecf5c. */
#include "g2m_b07.h"

u32 gen_tail_001ed054(void)
{
    return gen_tailcallee_001ed054_001ecf5c(GT_LOAD_P(void, gen_ptr_004f18c0));
}
