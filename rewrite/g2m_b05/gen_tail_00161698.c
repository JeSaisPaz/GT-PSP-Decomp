/* GT PSP EBOOT 0x00161698 - true tail call to 0x001615b4. */
#include "g2m_b05.h"

u32 gen_tail_00161698(void)
{
    return gen_tailcallee_00161698_001615b4(GT_LOAD_P(void, gen_ptr_004efa4c));
}
