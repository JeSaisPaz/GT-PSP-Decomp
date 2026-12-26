/* GT PSP EBOOT 0x001b17d8 - true tail call to 0x001b16f8. */
#include "g2m_b06.h"

u32 gen_tail_001b17d8(void)
{
    return gen_tailcallee_001b17d8_001b16f8(GT_LOAD_P(void, gen_ptr_004f0bd4));
}
