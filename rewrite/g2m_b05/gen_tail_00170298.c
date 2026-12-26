/* GT PSP EBOOT 0x00170298 - true tail call to 0x00170180. */
#include "g2m_b05.h"

u32 gen_tail_00170298(void)
{
    return gen_tailcallee_00170298_00170180(GT_LOAD_P(void, gen_ptr_004eff7c));
}
