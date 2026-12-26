/* GT PSP EBOOT 0x00176238 - true tail call to 0x00175d50. */
#include "g2m_b05.h"

u32 gen_tail_00176238(void)
{
    return gen_tailcallee_00176238_00175d50(GT_LOAD_P(void, gen_ptr_004f0060));
}
