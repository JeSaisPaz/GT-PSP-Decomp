/* GT PSP EBOOT 0x001d0e34 - true tail call to 0x001d0d6c. */
#include "g2m_b07.h"

void gen_tail_001d0e34(void)
{
    gen_tailcallee_001d0e34_001d0d6c(GT_LOAD_P(void, gen_ptr_004f1170));
}
