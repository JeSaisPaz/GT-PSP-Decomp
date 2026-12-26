/* GT PSP EBOOT 0x001aee88 - true tail call to 0x001ae5b4. */
#include "g2m_b06.h"

u32 gen_tail_001aee88(void)
{
    return gen_tailcallee_001aee88_001ae5b4(GT_LOAD_P(void, gen_ptr_004f09d4));
}
