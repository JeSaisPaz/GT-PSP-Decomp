/* GT PSP EBOOT 0x001fa114 - true tail call to 0x001fa04c. */
#include "g2m_b07.h"

void gen_tail_001fa114(void)
{
    gen_tailcallee_001fa114_001fa04c(GT_LOAD_P(void, gen_ptr_004f1bd8));
}
