/* GT PSP EBOOT 0x0028a634 - true tail call to 0x0028a554. */
#include "g2m_b10.h"

u32 gen_tail_0028a634(void)
{
    return gen_tailcallee_0028a634_0028a554(GT_LOAD_P(void, gen_ptr_004fb5e4));
}
