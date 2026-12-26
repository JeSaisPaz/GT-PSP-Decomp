/* GT PSP EBOOT 0x00251c98 - true tail call to 0x00251bb8. */
#include "g2m_b09.h"

u32 gen_tail_00251c98(void)
{
    return gen_tailcallee_00251c98_00251bb8(GT_LOAD_P(void, gen_ptr_004f2e04));
}
