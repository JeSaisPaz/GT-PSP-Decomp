/* GT PSP EBOOT 0x001d55c4 - true tail call to 0x001d5080. */
#include "g2m_b07.h"

void gen_tail_001d55c4(void)
{
    gen_tailcallee_001d55c4_001d5080(GT_LOAD_P(void, gen_ptr_004f1294));
}
