/* GT PSP EBOOT 0x0018c5c0 - true tail call to 0x0018c190. */
#include "g2m_b06.h"

u32 gen_tail_0018c5c0(void)
{
    return gen_tailcallee_0018c5c0_0018c190(GT_LOAD_P(void, gen_ptr_004f0370));
}
