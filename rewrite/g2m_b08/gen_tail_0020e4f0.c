/* GT PSP EBOOT 0x0020e4f0 - true tail call to 0x0020e3e8. */
#include "g2m_b08.h"

u32 gen_tail_0020e4f0(void)
{
    return gen_tailcallee_0020e4f0_0020e3e8(GT_LOAD_P(void, gen_ptr_004f220c));
}
