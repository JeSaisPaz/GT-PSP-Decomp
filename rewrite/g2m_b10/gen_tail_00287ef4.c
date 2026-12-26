/* GT PSP EBOOT 0x00287ef4 - true tail call to 0x00287d64. */
#include "g2m_b10.h"

void gen_tail_00287ef4(void)
{
    gen_tailcallee_00287ef4_00287d64(GT_LOAD_P(void, gen_ptr_004fb5c8));
}
