/* GT PSP EBOOT 0x0020b030 - true tail call to 0x0020af38. */
#include "g2m_b08.h"

u32 gen_tail_0020b030(void)
{
    return gen_tailcallee_0020b030_0020af38(GT_LOAD_P(void, gen_ptr_004f2114));
}
