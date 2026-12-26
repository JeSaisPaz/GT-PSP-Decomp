/* GT PSP EBOOT 0x00217e64 - true tail call to 0x00217cc4. */
#include "g2m_b08.h"

u32 gen_tail_00217e64(void)
{
    return gen_tailcallee_00217e64_00217cc4(GT_LOAD_P(void, gen_ptr_004f2428));
}
