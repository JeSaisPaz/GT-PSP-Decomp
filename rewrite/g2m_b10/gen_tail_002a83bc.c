/* GT PSP EBOOT 0x002a83bc - true tail call to 0x002a82dc. */
#include "g2m_b10.h"

u32 gen_tail_002a83bc(void)
{
    return gen_tailcallee_002a83bc_002a82dc(GT_LOAD_P(void, gen_ptr_004fb850));
}
