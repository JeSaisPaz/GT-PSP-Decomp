/* GT PSP EBOOT 0x001f3534 - true tail call to 0x001f3298. */
#include "g2m_b07.h"

void gen_tail_001f3534(void)
{
    gen_tailcallee_001f3534_001f3298(GT_LOAD_P(void, gen_ptr_004f19f4));
}
