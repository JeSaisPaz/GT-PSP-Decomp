/* GT PSP EBOOT 0x001afcd8 - true tail call to 0x001afbb0. */
#include "g2m_b06.h"

u32 gen_tail_001afcd8(void)
{
    return gen_tailcallee_001afcd8_001afbb0(GT_LOAD_P(void, gen_ptr_004f0b8c));
}
