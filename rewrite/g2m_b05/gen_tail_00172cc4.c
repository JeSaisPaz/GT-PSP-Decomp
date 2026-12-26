/* GT PSP EBOOT 0x00172cc4 - true tail call to 0x00172be4. */
#include "g2m_b05.h"

u32 gen_tail_00172cc4(void)
{
    return gen_tailcallee_00172cc4_00172be4(GT_LOAD_P(void, gen_ptr_004f0028));
}
