/* GT PSP EBOOT 0x001cfcb0 - true tail call to 0x001cf1c0. */
#include "g2m_b07.h"

u32 gen_tail_001cfcb0(void)
{
    return gen_tailcallee_001cfcb0_001cf1c0(GT_LOAD_P(void, gen_ptr_004f0f8c));
}
