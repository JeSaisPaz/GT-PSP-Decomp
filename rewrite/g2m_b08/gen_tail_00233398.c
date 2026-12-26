/* GT PSP EBOOT 0x00233398 - true tail call to 0x00233258. */
#include "g2m_b08.h"

u32 gen_tail_00233398(void)
{
    return gen_tailcallee_00233398_00233258(GT_LOAD_P(void, gen_ptr_004f2710));
}
